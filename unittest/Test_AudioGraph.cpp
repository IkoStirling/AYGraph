#include <AYGraph/AudioGraph.h>
#include <AYGraph/AudioGraphRuntime.h>
#include <AYGraph/EvaluationContext.h>
#include <AYGraph/MathNodes.h>
#include <AYGraph/VectorNodes.h>
#include <AYAudio.h>
#include <AYEntity/EntityImpl.h>
#include <AYEntity/World.h>
#include <AYEntity/components/TransformComponent.h>

#include "AYTest.h"

#include <algorithm>
#include <vector>

using namespace ayt::graph;
using namespace ayt::audio;

namespace {

AudioSettings defaultSettings() {
    AudioSettings s{};
    s.backend = AudioBackendKind::Null;
    s.sampleRate = 48000;
    s.channels = 2;
    s.commandQueueCapacity = 32;
    s.maxVoices = 8;
    s.maxClips = 8;
    return s;
}

std::vector<float> g_pcm;

AudioClipId registerTone(AudioEngine& engine) {
    g_pcm.assign(128, 0.35f);
    AudioClipDesc desc{};
    desc.sampleRate = 48000;
    desc.channels = 1;
    desc.format = AudioSampleFormat::F32;
    desc.frameCount = 128;
    desc.pcmData = g_pcm.data();
    return engine.registerClip(desc);
}

} // namespace

TEST_SUITE(AudioGraphTests)
TEST_CASE(exhausted_ids_leave_graph_unchanged) {
    AudioGraph graph;
    for (unsigned i=1; i<65536; ++i) CHECK(graph.addStopAll() == i);
    CHECK(graph.find(65535) != nullptr);
    CHECK(graph.addTrigger("exhausted") == InvalidAudioGraphNodeId);
    CHECK(graph.nodes().size() == 65536);
}

    TEST_CASE(ValidateRejectsDuplicateTriggers) {
        AudioGraph g;
        CHECK(g.addTrigger("a") != InvalidAudioGraphNodeId);
        CHECK(g.addTrigger("a") != InvalidAudioGraphNodeId);
        std::string err;
        CHECK(!g.validate(&err));
        CHECK(!err.empty());
    }

    TEST_CASE(ValidateRejectsCycle) {
        AudioGraph g;
        const auto a = g.addTrigger("t");
        const auto b = g.addStopAll();
        CHECK(g.connect(a, b));
        CHECK(g.connect(b, a));
        std::string err;
        CHECK(!g.validate(&err));
    }

    TEST_CASE(TriggerPlaysClipAndSetsBusGain) {
        AudioEngine engine;
        CHECK(engine.initialize(defaultSettings()));
        const AudioClipId clip = registerTone(engine);
        CHECK(clip != InvalidClipId);

        AudioGraph g;
        const auto trig = g.addTrigger("combat");
        AudioGraphPlayClipParams play{};
        play.clip = clip;
        play.bus = AudioBus::Sfx;
        play.volume = 1.0f;
        const auto playN = g.addPlayClip(play);
        AudioGraphSetBusGainParams gain{};
        gain.bus = AudioBus::Music;
        gain.linearGain = 0.35f;
        const auto gainN = g.addSetBusGain(gain);
        CHECK(g.connect(trig, playN));
        CHECK(g.connect(trig, gainN));

        AudioGraphRuntime rt;
        rt.bind(&engine);
        std::string err;
        CHECK(rt.load(g, &err));

        CHECK(rt.trigger("combat"));
        CHECK(rt.lastExecutedCount() >= 3u); // trigger + play + gain
        CHECK(engine.activeVoiceCount() >= 1u);
        CHECK_FLOAT_EQ(engine.mixer().getBusGain(AudioBus::Music), 0.35f, 1e-4f);

        engine.shutdown();
    }

    TEST_CASE(UnknownTriggerReturnsFalse) {
        AudioEngine engine;
        CHECK(engine.initialize(defaultSettings()));

        AudioGraph g;
        g.addTrigger("only");
        AudioGraphRuntime rt;
        rt.bind(&engine);
        CHECK(rt.load(g));
        CHECK(!rt.trigger("missing"));

        engine.shutdown();
    }

    TEST_CASE(JoinedNodeWaitsForEveryReachableInput) {
        for (const bool gainFirst : {true, false}) {
            AudioEngine engine;
            CHECK(engine.initialize(defaultSettings()));
            AudioGraph graph;
            const auto trigger = graph.addTrigger("joined");
            const auto other = graph.addTrigger("other");
            AudioGraphSetBusGainParams gain{};
            gain.linearGain = 0.5f;
            const auto first = gainFirst ? graph.addSetBusGain(gain) : graph.addStopAll();
            const auto second = gainFirst ? graph.addStopAll() : graph.addSetBusGain(gain);
            AudioGraphPlayClipParams play{};
            play.clip = registerTone(engine);
            play.loop = true;
            const auto joined = graph.addPlayClip(play);
            CHECK(graph.connect(trigger, first));
            CHECK(graph.connect(trigger, second));
            CHECK(graph.connect(first, joined));
            CHECK(graph.connect(second, joined));
            CHECK(graph.connect(other, joined));

            AudioGraphRuntime runtime;
            runtime.bind(&engine);
            CHECK(runtime.load(graph));
            CHECK(runtime.trigger("joined"));
            CHECK(runtime.lastExecutedCount() == 4u);
            engine.submitFrame(0.0f);
            CHECK(engine.activeVoiceCount() == 1u);
            float mixed[64]{};
            engine.render(mixed, 32);
            CHECK(std::ranges::any_of(mixed, [](float sample) { return sample > 0.0f; }));
            engine.shutdown();
        }
    }

    TEST_CASE(EmitterCueUsesTheWorldPositionOfAParentedEntity) {
        auto& world = ayt::entity::World::instance();
        CHECK(world.initialize());
        auto* parent = world.createSpatialEntity();
        auto* emitter = world.createSpatialEntity();
        CHECK(parent != nullptr);
        CHECK(emitter != nullptr);
        if (parent == nullptr || emitter == nullptr) {
            world.shutdown();
            return;
        }
        parent->getComponent<ayt::entity::Transform>()->position = {100, 0, 0};
        emitter->getComponent<ayt::entity::Transform>()->position = {3, 0, 0};
        emitter->setName("graph-cue-emitter");

        const auto settings = defaultSettings();
        AudioEngine engine;
        CHECK(engine.initialize(settings));
        AudioGraph graph;
        const auto trigger = graph.addTrigger("ring");
        AudioGraphEmitterCueParams cue{};
        cue.clip = registerTone(engine);
        cue.entityName = "graph-cue-emitter";
        cue.loop = true;
        CHECK(graph.connect(trigger, graph.addEmitterCue(cue)));
        AudioGraphRuntime runtime;
        runtime.bind(&engine);
        runtime.bindWorld(&world);
        CHECK(runtime.load(graph));

        const auto checkVoicePosition = [&](float expectedX) {
            CHECK(runtime.trigger("ring"));
            bool found = false;
            for (uint32_t i = 0; i < settings.maxVoices; ++i) {
                if (const auto* voice = engine.voiceAt(i); voice && voice->clip == cue.clip) {
                    CHECK(voice->spatial.mode == SpatializationParams::Mode::World);
                    CHECK_FLOAT_EQ(voice->spatial.position.x, expectedX, 1e-4f);
                    found = true;
                }
            }
            CHECK(found);
            engine.stopAll();
            engine.submitFrame(0.0f);
        };
        checkVoicePosition(3.0f);
        CHECK(emitter->setSpatialParent(parent));
        checkVoicePosition(103.0f);
        engine.shutdown();
        world.shutdown();
    }

    TEST_CASE(ConfigureDuckAndStopAll) {
        AudioEngine engine;
        CHECK(engine.initialize(defaultSettings()));
        const AudioClipId clip = registerTone(engine);

        AudioGraph g;
        const auto trig = g.addTrigger("boss");
        AudioGraphConfigureDuckParams duck{};
        duck.depthDb = -12.0f;
        const auto duckN = g.addConfigureDuck(duck);
        AudioGraphPlayClipParams play{};
        play.clip = clip;
        play.loop = true;
        const auto playN = g.addPlayClip(play);
        const auto stop = g.addStopAll();
        // boss → duck → play; separate cue stop_all
        CHECK(g.connect(trig, duckN));
        CHECK(g.connect(duckN, playN));

        const auto stopTrig = g.addTrigger("silence");
        CHECK(g.connect(stopTrig, stop));

        AudioGraphRuntime rt;
        rt.bind(&engine);
        CHECK(rt.load(g));
        CHECK(rt.trigger("boss"));
        CHECK(engine.activeVoiceCount() >= 1u);
        CHECK(rt.trigger("silence"));
        engine.submitFrame(0.0f);
        CHECK(engine.activeVoiceCount() == 0u);

        engine.shutdown();
    }

TEST_SUITE_END

TEST_SUITE(MathAndVectorNodeTests)

    TEST_CASE(AddUsesIndependentPinValues) {
        AddNode node;
        AddNode other;
        const auto a = node.getInput("inA")->id;
        const auto b = node.getInput("inB")->id;
        const auto out = node.getOutput("out")->id;
        CHECK(a != 0 && b != 0 && out != 0);
        CHECK(a != b && a != out && b != out);
        CHECK(other.getInput("inA")->id != a);
        CHECK(node.getInput("inA")->direction == PinDirection::Input);
        CHECK(node.getOutput("out")->direction == PinDirection::Output);

        EvaluationContext context;
        context.setOutput(a, 2.0f);
        context.setOutput(b, 7.0f);
        node.evaluate(context);
        CHECK(context.hasInput(out));
        CHECK(context.getInput<float>(out) == 9.0f);
        CHECK(context.getInput<float>(a) == 2.0f);
        CHECK(context.getInput<float>(b) == 7.0f);
    }

    TEST_CASE(VectorComponentsRoundTripThroughPublicPins) {
        CombineVectorNode combine;
        SplitVectorNode split;
        SwizzleNode swizzle;
        EvaluationContext context;
        context.setOutput(combine.getInput("x")->id, 2.0f);
        context.setOutput(combine.getInput("y")->id, -7.0f);
        context.setOutput(combine.getInput("z")->id, 0.5f);
        combine.evaluate(context);
        const auto combined = combine.getOutput("out")->id;
        CHECK(context.hasInput(combined));
        context.setOutput(split.getInput("in")->id,
                          context.getInput<ayt::math::FVector3>(combined));
        split.evaluate(context);
        CHECK(context.getInput<float>(split.getOutput("x")->id) == 2.0f);
        CHECK(context.getInput<float>(split.getOutput("y")->id) == -7.0f);
        CHECK(context.getInput<float>(split.getOutput("z")->id) == 0.5f);

        context.setOutput(swizzle.getInput("in")->id, ayt::math::FVector4{4, 3, 2, 1});
        swizzle.evaluate(context);
        const auto output = context.getInput<ayt::math::FVector4>(swizzle.getOutput("out")->id);
        CHECK(output.x == 4.0f && output.y == 3.0f && output.z == 2.0f && output.w == 1.0f);
    }

TEST_SUITE_END

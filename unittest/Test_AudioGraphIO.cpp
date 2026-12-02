#include <AYGraph/AudioGraph.h>
#include <AYGraph/AudioGraphIO.h>
#include <AYGraph/AudioGraphRuntime.h>
#include <AYAudio.h>
#include <AYEntity.h>
#include <AYEntity/World.h>
#include <AYEntity/components/TransformComponent.h>

#include "AYTest.h"

#include <string>
#include <vector>

using namespace ayt::graph;
using namespace ayt::audio;
using namespace ayt::entity;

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
    g_pcm.assign(64, 0.2f);
    AudioClipDesc desc{};
    desc.sampleRate = 48000;
    desc.channels = 1;
    desc.format = AudioSampleFormat::F32;
    desc.frameCount = 64;
    desc.pcmData = g_pcm.data();
    return engine.registerClip(desc);
}

} // namespace

TEST_SUITE(AudioGraphIOTests)

    TEST_CASE(JsonRoundTripPreservesTriggersAndEdges) {
        AudioGraph g;
        const auto t = g.addTrigger("combat");
        AudioGraphPlayClipParams play{};
        play.clip = 3;
        play.bus = AudioBus::Sfx;
        play.volume = 0.8f;
        play.spatial.stereoPan = 0.75f;
        play.spatial.reverbSend = 0.5f;
        play.spatial.maxDistance = 44.f;
        const auto p = g.addPlayClip(play);
        AudioGraphSetBusGainParams gain{};
        gain.bus = AudioBus::Music;
        gain.linearGain = 0.4f;
        const auto b = g.addSetBusGain(gain);
        AudioGraphStreamPlayParams stream{};
        stream.path = "bgm/boss.ogg";
        stream.bus = AudioBus::Music;
        stream.loop = true;
        const auto s = g.addStreamPlay(stream);
        CHECK(g.connect(t, p));
        CHECK(g.connect(t, b));
        CHECK(g.connect(t, s));

        std::string json;
        std::string err;
        CHECK(saveAudioGraphToString(g, json, &err));
        CHECK(json.find("combat") != std::string::npos);
        CHECK(json.find("StreamPlay") != std::string::npos);

        AudioGraph loaded;
        CHECK(loadAudioGraphFromString(json, loaded, &err));
        CHECK(loaded.validate(&err));
        CHECK(loaded.find(p)->playClip.spatial.stereoPan == 0.75f);
        CHECK(loaded.find(p)->playClip.spatial.reverbSend == 0.5f);
        CHECK(loaded.find(p)->playClip.spatial.maxDistance == 44.f);
        CHECK(!loadAudioGraphFromString("{", loaded, &err));
        CHECK(!err.empty());
        CHECK(loaded.find(p) != nullptr);

        // Re-load into runtime and fire.
        AudioEngine engine;
        CHECK(engine.initialize(defaultSettings()));
        // Remap clip id 3 → real clip after load (file stores numeric id).
        // Rebuild a tiny executable graph from loaded structure by re-trigger path:
        AudioGraphRuntime rt;
        // Patch: register real clip and rebuild play node with real id for smoke.
        const AudioClipId clip = registerTone(engine);
        AudioGraph exec;
        const auto et = exec.addTrigger("combat");
        AudioGraphPlayClipParams play2{};
        play2.clip = clip;
        play2.bus = AudioBus::Sfx;
        CHECK(exec.connect(et, exec.addPlayClip(play2)));
        AudioGraphSetBusGainParams gain2{};
        gain2.bus = AudioBus::Music;
        gain2.linearGain = 0.4f;
        CHECK(exec.connect(et, exec.addSetBusGain(gain2)));
        rt.bind(&engine);
        CHECK(rt.load(exec));
        CHECK(rt.trigger("combat"));
        CHECK_FLOAT_EQ(engine.mixer().getBusGain(AudioBus::Music), 0.4f, 1e-4f);
        engine.shutdown();
    }

    TEST_CASE(FileRoundTrip) {
        AudioGraph g;
        const auto t = g.addTrigger("ping");
        AudioGraphEmitterCueParams cue{};
        cue.entityName = "Door";
        cue.clip = 9;
        CHECK(g.connect(t, g.addEmitterCue(cue)));

        const std::string path = ayt::test::testTmpPath("sample.ayagraph");
        std::string err;
        CHECK(saveAudioGraphToFile(g, path, &err));

        AudioGraph loaded;
        CHECK(loadAudioGraphFromFile(path, loaded, &err));
        bool foundEmitter = false;
        for (const auto& n : loaded.nodes()) {
            if (n.id == InvalidAudioGraphNodeId) continue;
            if (n.kind == AudioGraphNodeKind::EmitterCue) {
                CHECK(n.emitterCue.entityName == "Door");
                CHECK_INT_EQ(static_cast<int>(n.emitterCue.clip), 9);
                foundEmitter = true;
            }
        }
        CHECK(foundEmitter);
    }

    TEST_CASE(DuplicateSerializedNodeIdsPreserveTheExistingGraph) {
        AudioGraph source;
        const auto trigger = source.addTrigger("source");
        const auto stop = source.addStopAll();
        const auto gain = source.addSetBusGain({});
        CHECK(source.connect(trigger, stop));
        std::string json;
        CHECK(saveAudioGraphToString(source, json));
        const std::string originalId = "\"id\": " + std::to_string(gain);
        const auto at = json.find(originalId);
        CHECK(at != std::string::npos);
        if (at == std::string::npos) return;
        json.replace(at, originalId.size(), "\"id\": " + std::to_string(stop));

        AudioGraph current;
        const auto keep = current.addTrigger("keep");
        std::string error;
        CHECK(!loadAudioGraphFromString(json, current, &error));
        CHECK(error.find("duplicate audio graph node id") != std::string::npos);
        const auto* keptNode = current.find(keep);
        CHECK(keptNode != nullptr);
        if (keptNode != nullptr) CHECK(keptNode->trigger.name == "keep");
        CHECK(current.edges().empty());
    }

    TEST_CASE(RoundTrippedPreviewCueKeepsThePreviewBus) {
        const auto settings = defaultSettings();
        AudioEngine engine;
        CHECK(engine.initialize(settings));
        AudioGraph graph;
        const auto trigger = graph.addTrigger("preview");
        AudioGraphPlayClipParams play{};
        play.clip = registerTone(engine);
        play.bus = AudioBus::Preview;
        CHECK(graph.connect(trigger, graph.addPlayClip(play)));

        std::string json;
        CHECK(saveAudioGraphToString(graph, json));
        AudioGraph loaded;
        CHECK(loadAudioGraphFromString(json, loaded));
        AudioGraphRuntime runtime;
        runtime.bind(&engine);
        CHECK(runtime.load(loaded));
        CHECK(runtime.trigger("preview"));
        bool found = false;
        for (uint32_t i = 0; i < settings.maxVoices; ++i) {
            if (const auto* voice = engine.voiceAt(i); voice && voice->clip == play.clip) {
                CHECK(voice->bus == AudioBus::Preview);
                found = true;
            }
        }
        CHECK(found);
        engine.shutdown();
    }

TEST_SUITE_END

TEST_SUITE(AudioGraphEmitterCueTests)

    TEST_CASE(EmitterCuePlaysAtEntityTransform) {
        World& world = World::instance();
        world.shutdown();
        CHECK(world.initialize());

        AudioEngine engine;
        CHECK(engine.initialize(defaultSettings()));
        const AudioClipId clip = registerTone(engine);

        Entity* e = world.createEntity();
        e->setName("Door");
        auto* em = e->addComponent<AudioEmitterComponent>();
        auto* xf = e->addComponent<Transform>();
        em->clip = clip;
        xf->position = {7.0f, 0.0f, 0.0f};

        AudioGraph g;
        const auto t = g.addTrigger("open");
        AudioGraphEmitterCueParams cue{};
        cue.entityName = "Door";
        cue.clip = InvalidClipId; // use emitter.clip
        cue.bus = AudioBus::Sfx;
        CHECK(g.connect(t, g.addEmitterCue(cue)));

        AudioGraphRuntime rt;
        rt.bind(&engine);
        rt.bindWorld(&world);
        CHECK(rt.load(g));
        CHECK(rt.trigger("open"));
        CHECK(engine.activeVoiceCount() >= 1u);

        bool found = false;
        for (uint32_t i = 0; i < engine.settings().maxVoices; ++i) {
            const VoiceRuntime* vr = engine.voiceAt(i);
            if (vr && vr->playing && vr->clip == clip) {
                CHECK_FLOAT_EQ(vr->spatial.position.x, 7.0f, 1e-4f);
                found = true;
                break;
            }
        }
        CHECK(found);

        engine.shutdown();
        world.shutdown();
    }

TEST_SUITE_END

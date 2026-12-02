#pragma once
// AYGraph/AudioGraphTypes.h — POD node / edge types for AudioGraph

#include <AYAudio/AudioTypes.h>

#include <cstdint>
#include <string>

namespace ayt::graph
{

using AudioGraphNodeId = uint32_t;
constexpr AudioGraphNodeId InvalidAudioGraphNodeId = 0;

enum class AudioGraphNodeKind : uint8_t {
    Trigger = 1,
    PlayClip,
    SetBusGain,
    ConfigureDuck,
    StopAll,
    StreamPlay,   // v0.5 / v1: long BGM via AudioSubSystem::playStreamingFile
    EmitterCue,   // v1: play using the named entity's AudioEmitter and world position
};

struct AudioGraphTriggerParams {
    std::string name; // unique within a graph
};

struct AudioGraphPlayClipParams {
    /// A process-local handle for a graph built and executed in memory.
    ayt::audio::AudioClipId clip = ayt::audio::InvalidClipId;
    ayt::audio::AudioBus bus = ayt::audio::AudioBus::Sfx;
    float volume = 1.0f;
    bool loop = false;
    ayt::audio::SpatializationParams spatial{};
    /// Stable asset key for saved graphs. Takes precedence over clip.
    std::string clipKey;
};

struct AudioGraphSetBusGainParams {
    ayt::audio::AudioBus bus = ayt::audio::AudioBus::Master;
    float linearGain = 1.0f;
};

struct AudioGraphConfigureDuckParams {
    float depthDb = -9.0f;
    float attackPerSec = 24.0f;
    float releasePerSec = 6.0f;
};

struct AudioGraphStreamPlayParams {
    std::string path; // loose .wav/.mp3/.ogg or cooked path handled by host
    ayt::audio::AudioBus bus = ayt::audio::AudioBus::Music;
    float volume = 1.0f;
    bool loop = false;
};

struct AudioGraphEmitterCueParams {
    ayt::audio::AudioClipId clip = ayt::audio::InvalidClipId; // 0 = use emitter.clip
    std::string entityName;
    ayt::audio::AudioBus bus = ayt::audio::AudioBus::Sfx;
    float volume = 1.0f;
    bool loop = false;
};

struct AudioGraphNode {
    AudioGraphNodeId id = InvalidAudioGraphNodeId;
    AudioGraphNodeKind kind = AudioGraphNodeKind::Trigger;
    std::string debugName;

    AudioGraphTriggerParams trigger{};
    AudioGraphPlayClipParams playClip{};
    AudioGraphSetBusGainParams setBusGain{};
    AudioGraphConfigureDuckParams configureDuck{};
    AudioGraphStreamPlayParams streamPlay{};
    AudioGraphEmitterCueParams emitterCue{};
};

struct AudioGraphEdge {
    AudioGraphNodeId from = InvalidAudioGraphNodeId;
    AudioGraphNodeId to = InvalidAudioGraphNodeId;
};

} // namespace ayt::graph

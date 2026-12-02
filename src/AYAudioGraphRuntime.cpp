#include <AYGraph/AudioGraphRuntime.h>

#include <AYAudio/AudioEngine.h>
#include <AYAudio/AudioSubSystem.h>
#include <AYEntity.h>
#include <AYEntity/World.h>
#include <AYAudio/components/AudioEmitterComponent.h>

#include <algorithm>
#include <utility>

namespace ayt::graph
{

void AudioGraphRuntime::bind(ayt::audio::AudioEngine* engine) {
    _engine = engine;
}

void AudioGraphRuntime::bindClipResolver(ClipResolver resolver) {
    _clipResolver = std::move(resolver);
}

void AudioGraphRuntime::bindSubSystem(ayt::audio::AudioSubSystem* sub) {
    _subSystem = sub;
}

void AudioGraphRuntime::bindWorld(ayt::entity::World* world) {
    _world = world;
}

void AudioGraphRuntime::clear() {
    _nodes.clear();
    _edges.clear();
    _triggers.clear();
    _out.clear();
    _lastExecuted = 0;
}

bool AudioGraphRuntime::load(const AudioGraph& graph, std::string* outError) {
    std::string err;
    if (!graph.validate(&err)) {
        if (outError) {
            *outError = err;
        }
        return false;
    }

    clear();
    _nodes = graph.nodes();
    _edges = graph.edges();
    _out.assign(_nodes.size(), {});

    for (const AudioGraphEdge& e : _edges) {
        if (e.from < _out.size()) {
            _out[e.from].push_back(e.to);
        }
    }
    for (auto& list : _out) {
        std::sort(list.begin(), list.end());
    }

    for (const AudioGraphNode& n : _nodes) {
        if (n.id == InvalidAudioGraphNodeId) {
            continue;
        }
        if (n.kind == AudioGraphNodeKind::Trigger) {
            _triggers[n.trigger.name] = n.id;
        }
    }
    return true;
}

void AudioGraphRuntime::_executeNode(AudioGraphNodeId id) {
    const AudioGraphNode& n = _nodes[id];

    switch (n.kind) {
        case AudioGraphNodeKind::Trigger:
            break;
        case AudioGraphNodeKind::PlayClip: {
            if (!_engine) break;
            auto clip = n.playClip.clip;
            if (!n.playClip.clipKey.empty()) {
                clip = _clipResolver ? _clipResolver(n.playClip.clipKey) : ayt::audio::InvalidClipId;
            }
            if (clip != ayt::audio::InvalidClipId) {
                _engine->play(clip, n.playClip.bus, n.playClip.spatial,
                              n.playClip.volume, n.playClip.loop);
            }
            break;
        }
        case AudioGraphNodeKind::SetBusGain:
            if (_engine) {
                _engine->setBusGain(n.setBusGain.bus, n.setBusGain.linearGain);
            }
            break;
        case AudioGraphNodeKind::ConfigureDuck:
            if (_engine) {
                _engine->setDucking(n.configureDuck.depthDb, n.configureDuck.attackPerSec,
                                    n.configureDuck.releasePerSec);
            }
            break;
        case AudioGraphNodeKind::StopAll:
            if (_engine) {
                _engine->stopAll();
            }
            break;
        case AudioGraphNodeKind::StreamPlay:
            if (_subSystem) {
                _subSystem->playStreamingFile(n.streamPlay.path, n.streamPlay.bus,
                                              n.streamPlay.loop, n.streamPlay.volume);
            }
            break;
        case AudioGraphNodeKind::EmitterCue: {
            if (_engine == nullptr || _world == nullptr) {
                break;
            }
            ayt::entity::Entity* ent = _world->findEntity(n.emitterCue.entityName.c_str());
            if (ent == nullptr) {
                break;
            }
            auto* emitter = ent->getComponent<ayt::audio::AudioEmitterComponent>();
            ayt::audio::SpatializationParams spatial{};
            ayt::audio::AudioClipId clip = n.emitterCue.clip;
            ayt::audio::AudioBus bus = n.emitterCue.bus;
            float volume = n.emitterCue.volume;
            bool loop = n.emitterCue.loop;
            if (emitter != nullptr) {
                spatial = emitter->spatial;
                if (clip == ayt::audio::InvalidClipId) {
                    clip = emitter->clip;
                }
            }
            ayt::math::FVector3 worldPosition;
            ayt::math::FQuaternion worldRotation;
            if (ent->worldPose(worldPosition, worldRotation)) {
                spatial.mode = ayt::audio::SpatializationParams::Mode::World;
                spatial.position = worldPosition;
                spatial.spatialBlend = 1.0f;
            }
            if (clip != ayt::audio::InvalidClipId) {
                _engine->play(clip, bus, spatial, volume, loop);
            }
            break;
        }
    }
    ++_lastExecuted;
}

bool AudioGraphRuntime::trigger(const std::string& triggerName) {
    _lastExecuted = 0;
    if (_nodes.empty()) {
        return false;
    }
    const auto it = _triggers.find(triggerName);
    if (it == _triggers.end()) {
        return false;
    }

    const AudioGraphNodeId root = it->second;
    std::vector<std::size_t> remainingInputs(_nodes.size(), 0);
    std::vector<AudioGraphNodeId> pending{root};
    // Only edges reached by this trigger contribute to the input counts.
    for (std::size_t i = 0; i < pending.size(); ++i) {
        for (const auto child : _out[pending[i]]) {
            if (remainingInputs[child]++ == 0) {
                pending.push_back(child);
            }
        }
    }

    pending.clear();
    pending.push_back(root);
    while (!pending.empty()) {
        const auto node = pending.back();
        pending.pop_back();
        _executeNode(node);
        const auto& children = _out[node];
        // The stack visits ready siblings in ascending node order.
        for (auto child = children.rbegin(); child != children.rend(); ++child) {
            if (--remainingInputs[*child] == 0) {
                pending.push_back(*child);
            }
        }
    }
    return _lastExecuted > 0;
}

} // namespace ayt::graph

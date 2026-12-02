#include <AYGraph/AudioGraph.h>

#include <algorithm>
#include <queue>
#include <unordered_map>
#include <unordered_set>

namespace ayt::graph
{

namespace {

constexpr AudioGraphNodeId kNodeLimit = 65536;

bool isValidId(AudioGraphNodeId id, size_t nodeCount) {
    return id != InvalidAudioGraphNodeId && id < nodeCount && id < kNodeLimit;
}

} // namespace

AudioGraphNodeId AudioGraph::_alloc(AudioGraphNodeKind kind, const char* debugName) {
    if (_nextId >= kNodeLimit) return InvalidAudioGraphNodeId;
    const AudioGraphNodeId id = _nextId++;
    if (_nodes.size() <= id) {
        _nodes.resize(static_cast<size_t>(id) + 1);
    }
    AudioGraphNode& n = _nodes[id];
    n = AudioGraphNode{};
    n.id = id;
    n.kind = kind;
    if (debugName != nullptr) {
        n.debugName = debugName;
    }
    return id;
}

bool AudioGraph::_hasNode(AudioGraphNodeId id) const {
    return isValidId(id, _nodes.size()) && _nodes[id].id == id;
}

AudioGraphNodeId AudioGraph::addTrigger(const std::string& name, const char* debugName) {
    if (name.empty()) {
        return InvalidAudioGraphNodeId;
    }
    const AudioGraphNodeId id = _alloc(AudioGraphNodeKind::Trigger, debugName);
    if (id == InvalidAudioGraphNodeId) return id;
    _nodes[id].trigger.name = name;
    if (_nodes[id].debugName.empty()) {
        _nodes[id].debugName = name;
    }
    return id;
}

AudioGraphNodeId AudioGraph::addPlayClip(const AudioGraphPlayClipParams& params,
                                        const char* debugName) {
    const AudioGraphNodeId id = _alloc(AudioGraphNodeKind::PlayClip, debugName);
    if (id == InvalidAudioGraphNodeId) return id;
    _nodes[id].playClip = params;
    return id;
}

AudioGraphNodeId AudioGraph::addSetBusGain(const AudioGraphSetBusGainParams& params,
                                          const char* debugName) {
    const AudioGraphNodeId id = _alloc(AudioGraphNodeKind::SetBusGain, debugName);
    if (id == InvalidAudioGraphNodeId) return id;
    _nodes[id].setBusGain = params;
    return id;
}

AudioGraphNodeId AudioGraph::addConfigureDuck(const AudioGraphConfigureDuckParams& params,
                                             const char* debugName) {
    const AudioGraphNodeId id = _alloc(AudioGraphNodeKind::ConfigureDuck, debugName);
    if (id == InvalidAudioGraphNodeId) return id;
    _nodes[id].configureDuck = params;
    return id;
}

AudioGraphNodeId AudioGraph::addStopAll(const char* debugName) {
    return _alloc(AudioGraphNodeKind::StopAll, debugName);
}

AudioGraphNodeId AudioGraph::addStreamPlay(const AudioGraphStreamPlayParams& params,
                                           const char* debugName) {
    if (params.path.empty()) {
        return InvalidAudioGraphNodeId;
    }
    const AudioGraphNodeId id = _alloc(AudioGraphNodeKind::StreamPlay, debugName);
    if (id == InvalidAudioGraphNodeId) return id;
    _nodes[id].streamPlay = params;
    return id;
}

AudioGraphNodeId AudioGraph::addEmitterCue(const AudioGraphEmitterCueParams& params,
                                           const char* debugName) {
    if (params.entityName.empty()) {
        return InvalidAudioGraphNodeId;
    }
    const AudioGraphNodeId id = _alloc(AudioGraphNodeKind::EmitterCue, debugName);
    if (id == InvalidAudioGraphNodeId) return id;
    _nodes[id].emitterCue = params;
    return id;
}

bool AudioGraph::connect(AudioGraphNodeId from, AudioGraphNodeId to) {
    if (!_hasNode(from) || !_hasNode(to) || from == to) {
        return false;
    }
    for (const AudioGraphEdge& e : _edges) {
        if (e.from == from && e.to == to) {
            return true; // idempotent
        }
    }
    _edges.push_back(AudioGraphEdge{from, to});
    return true;
}

const AudioGraphNode* AudioGraph::find(AudioGraphNodeId id) const {
    if (!_hasNode(id)) {
        return nullptr;
    }
    return &_nodes[id];
}

void AudioGraph::clear() {
    _nodes.clear();
    _edges.clear();
    _nextId = 1;
}

bool AudioGraph::_hasCycle(std::string* outError) const {
    // Kahn on nodes that exist.
    std::unordered_map<AudioGraphNodeId, int> indeg;
    std::unordered_map<AudioGraphNodeId, std::vector<AudioGraphNodeId>> out;
    for (const AudioGraphNode& n : _nodes) {
        if (n.id == InvalidAudioGraphNodeId) {
            continue;
        }
        indeg[n.id] = 0;
    }
    for (const AudioGraphEdge& e : _edges) {
        if (indeg.find(e.from) == indeg.end() || indeg.find(e.to) == indeg.end()) {
            if (outError) {
                *outError = "edge references missing node";
            }
            return true;
        }
        out[e.from].push_back(e.to);
        indeg[e.to]++;
    }

    std::queue<AudioGraphNodeId> q;
    for (const auto& kv : indeg) {
        if (kv.second == 0) {
            q.push(kv.first);
        }
    }
    size_t seen = 0;
    while (!q.empty()) {
        const AudioGraphNodeId u = q.front();
        q.pop();
        ++seen;
        for (AudioGraphNodeId v : out[u]) {
            if (--indeg[v] == 0) {
                q.push(v);
            }
        }
    }
    if (seen != indeg.size()) {
        if (outError) {
            *outError = "control graph contains a cycle";
        }
        return true;
    }
    return false;
}

bool AudioGraph::validate(std::string* outError) const {
    std::unordered_set<std::string> triggerNames;
    for (const AudioGraphNode& n : _nodes) {
        if (n.id == InvalidAudioGraphNodeId) {
            continue;
        }
        if (n.kind == AudioGraphNodeKind::Trigger) {
            if (n.trigger.name.empty()) {
                if (outError) {
                    *outError = "Trigger node has empty name";
                }
                return false;
            }
            if (!triggerNames.insert(n.trigger.name).second) {
                if (outError) {
                    *outError = "duplicate Trigger name: " + n.trigger.name;
                }
                return false;
            }
        }
        if (n.kind == AudioGraphNodeKind::PlayClip) {
            if (n.playClip.clip == ayt::audio::InvalidClipId && n.playClip.clipKey.empty()) {
                if (outError) {
                    *outError = "PlayClip node missing clip id or asset key";
                }
                return false;
            }
        }
        if (n.kind == AudioGraphNodeKind::StreamPlay) {
            if (n.streamPlay.path.empty()) {
                if (outError) {
                    *outError = "StreamPlay node missing path";
                }
                return false;
            }
        }
        if (n.kind == AudioGraphNodeKind::EmitterCue) {
            if (n.emitterCue.entityName.empty()) {
                if (outError) {
                    *outError = "EmitterCue node missing entityName";
                }
                return false;
            }
        }
    }
    for (const AudioGraphEdge& e : _edges) {
        if (!_hasNode(e.from) || !_hasNode(e.to)) {
            if (outError) {
                *outError = "edge references missing node";
            }
            return false;
        }
    }
    if (_hasCycle(outError)) {
        return false;
    }
    return true;
}

} // namespace ayt::graph

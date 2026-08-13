#include <AYAudioGraphRuntime.h>

#include <AYAudioEngine.h>

#include <algorithm>

namespace ayt::graph
{

void AudioGraphRuntime::bind(ayt::audio::AudioEngine* engine) {
    _engine = engine;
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

void AudioGraphRuntime::_executeNode(AudioGraphNodeId id, std::vector<uint8_t>& visited) {
    if (id == InvalidAudioGraphNodeId || id >= _nodes.size() || id >= visited.size()) {
        return;
    }
    if (visited[id]) {
        return;
    }
    visited[id] = 1;

    const AudioGraphNode& n = _nodes[id];
    if (n.id == InvalidAudioGraphNodeId || _engine == nullptr) {
        return;
    }

    switch (n.kind) {
        case AudioGraphNodeKind::Trigger:
            // Pure control — fall through to children.
            break;
        case AudioGraphNodeKind::PlayClip:
            _engine->play(n.playClip.clip, n.playClip.bus, n.playClip.spatial,
                          n.playClip.volume, n.playClip.loop);
            break;
        case AudioGraphNodeKind::SetBusGain:
            _engine->setBusGain(n.setBusGain.bus, n.setBusGain.linearGain);
            break;
        case AudioGraphNodeKind::ConfigureDuck:
            _engine->setDucking(n.configureDuck.depthDb, n.configureDuck.attackPerSec,
                                n.configureDuck.releasePerSec);
            break;
        case AudioGraphNodeKind::StopAll:
            _engine->stopAll();
            break;
    }
    ++_lastExecuted;

    if (id < _out.size()) {
        for (AudioGraphNodeId child : _out[id]) {
            _executeNode(child, visited);
        }
    }
}

bool AudioGraphRuntime::trigger(const std::string& triggerName) {
    _lastExecuted = 0;
    if (_engine == nullptr || !_engine->isInitialized() || _nodes.empty()) {
        return false;
    }
    const auto it = _triggers.find(triggerName);
    if (it == _triggers.end()) {
        return false;
    }

    std::vector<uint8_t> visited(_nodes.size(), 0);
    _executeNode(it->second, visited);
    return _lastExecuted > 0;
}

} // namespace ayt::graph

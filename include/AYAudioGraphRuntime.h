#pragma once
// AYAudioGraphRuntime.h — execute AudioGraph against an AudioEngine

#include <AYAudioGraph.h>

#include <string>
#include <unordered_map>
#include <vector>

namespace ayt::audio
{
class AudioEngine;
}

namespace ayt::graph
{

class AudioGraphRuntime {
public:
    void bind(ayt::audio::AudioEngine* engine);
    ayt::audio::AudioEngine* engine() const { return _engine; }

    // Copies graph; returns false if validate() fails.
    bool load(const AudioGraph& graph, std::string* outError = nullptr);
    void clear();

    bool isLoaded() const { return !_nodes.empty(); }

    // Fire a Trigger node by name; executes reachable subgraph this call.
    // Returns false if not loaded / unknown trigger / no engine.
    bool trigger(const std::string& triggerName);

    // How many nodes ran on the last successful trigger() (for tests).
    uint32_t lastExecutedCount() const { return _lastExecuted; }

private:
    void _executeNode(AudioGraphNodeId id, std::vector<uint8_t>& visited);

    ayt::audio::AudioEngine* _engine = nullptr;
    std::vector<AudioGraphNode> _nodes;
    std::vector<AudioGraphEdge> _edges;
    std::unordered_map<std::string, AudioGraphNodeId> _triggers;
    // adjacency: from → sorted list of to
    std::vector<std::vector<AudioGraphNodeId>> _out;
    uint32_t _lastExecuted = 0;
};

} // namespace ayt::graph

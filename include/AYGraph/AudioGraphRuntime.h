#pragma once
// AYGraph/AudioGraphRuntime.h — execute AudioGraph against AudioEngine (+ optional hosts)

#include <AYGraph/AudioGraph.h>

#include <string>
#include <unordered_map>
#include <vector>

namespace ayt::audio
{
class AudioEngine;
class AudioSubSystem;
}

namespace ayt::entity
{
class World;
}

namespace ayt::graph
{

class AudioGraphRuntime {
public:
    void bind(ayt::audio::AudioEngine* engine);
    void bindSubSystem(ayt::audio::AudioSubSystem* sub); // StreamPlay
    void bindWorld(ayt::entity::World* world);           // EmitterCue

    ayt::audio::AudioEngine* engine() const { return _engine; }

    // Copies graph; returns false if validate() fails.
    bool load(const AudioGraph& graph, std::string* outError = nullptr);
    void clear();

    bool isLoaded() const { return !_nodes.empty(); }

    // Fire a Trigger node by name; executes reachable subgraph this call.
    bool trigger(const std::string& triggerName);

    uint32_t lastExecutedCount() const { return _lastExecuted; }

private:
    void _executeNode(AudioGraphNodeId id, std::vector<uint8_t>& visited);

    ayt::audio::AudioEngine* _engine = nullptr;
    ayt::audio::AudioSubSystem* _subSystem = nullptr;
    ayt::entity::World* _world = nullptr;
    std::vector<AudioGraphNode> _nodes;
    std::vector<AudioGraphEdge> _edges;
    std::unordered_map<std::string, AudioGraphNodeId> _triggers;
    std::vector<std::vector<AudioGraphNodeId>> _out;
    uint32_t _lastExecuted = 0;
};

} // namespace ayt::graph

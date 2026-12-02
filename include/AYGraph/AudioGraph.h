#pragma once
// AYGraph/AudioGraph.h — authored control graph (cue / mix program)

#include <AYGraph/AudioGraphTypes.h>

#include <string>
#include <vector>

namespace ayt::graph
{

class AudioGraph {
public:
    AudioGraphNodeId addTrigger(const std::string& name, const char* debugName = nullptr);
    AudioGraphNodeId addPlayClip(const AudioGraphPlayClipParams& params,
                                 const char* debugName = nullptr);
    AudioGraphNodeId addSetBusGain(const AudioGraphSetBusGainParams& params,
                                   const char* debugName = nullptr);
    AudioGraphNodeId addConfigureDuck(const AudioGraphConfigureDuckParams& params,
                                      const char* debugName = nullptr);
    AudioGraphNodeId addStopAll(const char* debugName = nullptr);
    AudioGraphNodeId addStreamPlay(const AudioGraphStreamPlayParams& params,
                                   const char* debugName = nullptr);
    AudioGraphNodeId addEmitterCue(const AudioGraphEmitterCueParams& params,
                                   const char* debugName = nullptr);

    /// Add a control edge. Graph validation checks for dependency cycles.
    bool connect(AudioGraphNodeId from, AudioGraphNodeId to);

    const AudioGraphNode* find(AudioGraphNodeId id) const;
    const std::vector<AudioGraphNode>& nodes() const { return _nodes; }
    const std::vector<AudioGraphEdge>& edges() const { return _edges; }

    void clear();

    // Structural validation (no engine needed).
    bool validate(std::string* outError = nullptr) const;

private:
    AudioGraphNodeId _alloc(AudioGraphNodeKind kind, const char* debugName);
    bool _hasNode(AudioGraphNodeId id) const;
    bool _hasCycle(std::string* outError) const;

    std::vector<AudioGraphNode> _nodes; // index 0 unused; id == index
    std::vector<AudioGraphEdge> _edges;
    AudioGraphNodeId _nextId = 1;
};

} // namespace ayt::graph

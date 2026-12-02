#pragma once
// AYGraph/Graph.h - Main Graph class for AYGraph

#include "AYGraph/Node.h"
#include "AYGraph/Edge.h"
#include <nlohmann/json.hpp>
#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
#include <span>
#include <memory>

namespace ayt::graph
{

class Graph {
public:
    // ========== Node Management ==========

    uint64_t addNode(std::unique_ptr<Node> node);
    void removeNode(uint64_t nodeId);
    Node* getNode(uint64_t nodeId) const;

    template<typename T>
    T* getNode(uint64_t nodeId) const {
        return dynamic_cast<T*>(getNode(nodeId));
    }

    std::span<const std::unique_ptr<Node>> getAllNodes() const { return _nodes; }

    // ========== Connection Management ==========

    uint64_t connect(uint64_t fromNode, uint64_t fromPin,
                     uint64_t toNode, uint64_t toPin);
    void disconnect(uint64_t edgeId);
    void disconnectNode(uint64_t nodeId);  // Disconnect all node connections

    std::span<const Edge> getEdges() const { return _edges; }
    std::vector<uint64_t> getEdges(uint64_t pinId) const;

    // ========== Evaluation ==========

    // Topological sort
    std::vector<uint64_t> getExecutionOrder() const;

    // Evaluate (in topological order)
    void evaluate(EvaluationContext& ctx);

    // ========== Serialization ==========

    void saveToJSON(nlohmann::json& json) const;
    void loadFromJSON(const nlohmann::json& json);

    // ========== Query ==========

    bool hasCycle() const;  // Detect cycle (invalid)
    size_t nodeCount() const { return _nodes.size(); }
    size_t edgeCount() const { return _edges.size(); }

private:
    uint64_t _nextNodeId = 1;
    uint64_t _nextEdgeId = 1;

    std::vector<std::unique_ptr<Node>> _nodes;
    std::unordered_map<uint64_t, Node*> _nodeMap;  // id → Node*
    std::vector<Edge> _edges;
};

using JSON = nlohmann::json;

} // namespace ayt::graph

// AYGraph.cpp - Main Graph class implementation

#include "AYGraph/Graph.h"
#include "AYGraph/EvaluationContext.h"
#include <algorithm>
#include <unordered_set>

namespace ayt::graph
{

uint64_t Graph::addNode(std::unique_ptr<Node> node) {
    uint64_t id = _nextNodeId++;
    node->_id = id;
    _nodes.push_back(std::move(node));
    _nodeMap[id] = _nodes.back().get();
    return id;
}

void Graph::removeNode(uint64_t nodeId) {
    auto it = _nodeMap.find(nodeId);
    if (it == _nodeMap.end()) return;

    // Remove all edges connected to this node
    disconnectNode(nodeId);

    // Remove from nodes vector
    for (auto it2 = _nodes.begin(); it2 != _nodes.end(); ++it2) {
        if ((*it2)->id() == nodeId) {
            _nodes.erase(it2);
            break;
        }
    }
    _nodeMap.erase(nodeId);
}

Node* Graph::getNode(uint64_t nodeId) const {
    auto it = _nodeMap.find(nodeId);
    return (it != _nodeMap.end()) ? it->second : nullptr;
}

uint64_t Graph::connect(uint64_t fromNode, uint64_t fromPin,
                        uint64_t toNode, uint64_t toPin) {
    uint64_t edgeId = _nextEdgeId++;
    Edge edge{edgeId, fromNode, fromPin, toNode, toPin};
    _edges.push_back(edge);
    return edgeId;
}

void Graph::disconnect(uint64_t edgeId) {
    for (auto it = _edges.begin(); it != _edges.end(); ++it) {
        if (it->id == edgeId) {
            _edges.erase(it);
            break;
        }
    }
}

void Graph::disconnectNode(uint64_t nodeId) {
    _edges.erase(
        std::remove_if(_edges.begin(), _edges.end(),
            [nodeId](const Edge& e) { return e.fromNode == nodeId || e.toNode == nodeId; }),
        _edges.end()
    );
}

std::vector<uint64_t> Graph::getEdges(uint64_t pinId) const {
    std::vector<uint64_t> result;
    for (const auto& edge : _edges) {
        if (edge.fromPin == pinId || edge.toPin == pinId) {
            result.push_back(edge.id);
        }
    }
    return result;
}

std::vector<uint64_t> Graph::getExecutionOrder() const {
    std::vector<uint64_t> order;
    std::unordered_set<uint64_t> visited;
    std::unordered_set<uint64_t> tempVisited;

    std::function<bool(uint64_t)> dfs = [&](uint64_t nodeId) -> bool {
        if (tempVisited.count(nodeId)) return false;  // Cycle detected
        if (visited.count(nodeId)) return true;

        tempVisited.insert(nodeId);

        // Visit all nodes that this node depends on
        for (const auto& edge : _edges) {
            if (edge.fromNode == nodeId) {
                if (!dfs(edge.toNode)) return false;
            }
        }

        tempVisited.erase(nodeId);
        visited.insert(nodeId);
        order.push_back(nodeId);
        return true;
    };

    for (const auto& node : _nodes) {
        if (!visited.count(node->id())) {
            if (!dfs(node->id())) {
                return {};  // Cycle detected
            }
        }
    }

    std::reverse(order.begin(), order.end());
    return order;
}

void Graph::evaluate(EvaluationContext& ctx) {
    auto order = getExecutionOrder();
    for (uint64_t nodeId : order) {
        Node* node = getNode(nodeId);
        if (node) {
            node->evaluate(ctx);
        }
    }
}

bool Graph::hasCycle() const {
    std::unordered_set<uint64_t> visited;
    std::unordered_set<uint64_t> tempVisited;

    std::function<bool(uint64_t)> dfs = [&](uint64_t nodeId) -> bool {
        if (tempVisited.count(nodeId)) return true;
        if (visited.count(nodeId)) return false;

        tempVisited.insert(nodeId);
        for (const auto& edge : _edges) {
            if (edge.fromNode == nodeId) {
                if (dfs(edge.toNode)) return true;
            }
        }
        tempVisited.erase(nodeId);
        visited.insert(nodeId);
        return false;
    };

    for (const auto& node : _nodes) {
        if (dfs(node->id())) return true;
    }
    return false;
}

void Graph::saveToJSON(JSON& json) const {
    json["version"] = 1;
    json["nodes"] = JSON::array();
    json["edges"] = JSON::array();

    for (const auto& node : _nodes) {
        JSON nodeJson;
        nodeJson["id"] = node->id();
        nodeJson["name"] = node->name();
        nodeJson["pins"] = JSON::array();

        for (const auto& pin : node->inputs()) {
            JSON pinJson;
            pinJson["id"] = pin.id;
            pinJson["name"] = pin.name;
            pinJson["type"] = pinTypeToString(pin.type);
            nodeJson["pins"].push_back(pinJson);
        }

        json["nodes"].push_back(nodeJson);
    }

    for (const auto& edge : _edges) {
        JSON edgeJson;
        edgeJson["id"] = edge.id;
        edgeJson["fromNode"] = edge.fromNode;
        edgeJson["fromPin"] = edge.fromPin;
        edgeJson["toNode"] = edge.toNode;
        edgeJson["toPin"] = edge.toPin;
        json["edges"].push_back(edgeJson);
    }
}

void Graph::loadFromJSON(const JSON& json) {
    _nodes.clear();
    _nodeMap.clear();
    _edges.clear();
    _nextNodeId = 1;
    _nextEdgeId = 1;

    // Load nodes
    for (const auto& nodeJson : json["nodes"]) {
        // Node creation would need node registry or factory
        // This is a placeholder - actual implementation would need factory
    }

    // Load edges
    for (const auto& edgeJson : json["edges"]) {
        Edge edge;
        edge.id = edgeJson["id"];
        edge.fromNode = edgeJson["fromNode"];
        edge.fromPin = edgeJson["fromPin"];
        edge.toNode = edgeJson["toNode"];
        edge.toPin = edgeJson["toPin"];
        _edges.push_back(edge);
    }
}

} // namespace ayt::graph
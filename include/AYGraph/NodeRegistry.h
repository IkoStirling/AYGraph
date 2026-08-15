#pragma once
// AYGraph/NodeRegistry.h - Node registry for runtime node registration

#include "AYGraph/Node.h"
#include <functional>
#include <string>
#include <unordered_map>

namespace ayt::graph
{

// Node factory function type
using NodeFactory = std::function<std::unique_ptr<Node>()>;

// Node registry for runtime registration
class NodeRegistry {
public:
    static NodeRegistry& instance();

    // Register a node type
    void registerNode(const std::string& typeName, NodeFactory factory);

    // Create a node by type name
    std::unique_ptr<Node> createNode(const std::string& typeName) const;

    // Check if type exists
    bool hasNode(const std::string& typeName) const;

    // Get all registered type names
    std::vector<std::string> getRegisteredTypes() const;

private:
    NodeRegistry() = default;

    std::unordered_map<std::string, NodeFactory> _factories;
};

} // namespace ayt::graph
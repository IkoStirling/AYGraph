// AYNodeRegistry.cpp - Node registry implementation

#include "AYGraph/NodeRegistry.h"

namespace ayt::graph
{

NodeRegistry& NodeRegistry::instance() {
    static NodeRegistry registry;
    return registry;
}

void NodeRegistry::registerNode(const std::string& typeName, NodeFactory factory) {
    _factories[typeName] = factory;
}

std::unique_ptr<Node> NodeRegistry::createNode(const std::string& typeName) const {
    auto it = _factories.find(typeName);
    if (it != _factories.end()) {
        return it->second();
    }
    return nullptr;
}

bool NodeRegistry::hasNode(const std::string& typeName) const {
    return _factories.find(typeName) != _factories.end();
}

std::vector<std::string> NodeRegistry::getRegisteredTypes() const {
    std::vector<std::string> types;
    for (const auto& pair : _factories) {
        types.push_back(pair.first);
    }
    return types;
}

} // namespace ayt::graph
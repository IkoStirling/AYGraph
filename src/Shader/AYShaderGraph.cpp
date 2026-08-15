// AYShaderGraph.cpp - Shader graph implementation

#include "AYGraph/Shader/ShaderGraph.h"
#include "AYGraph/Shader/ShaderNode.h"

namespace ayt::graph::shader
{

uint64_t ShaderGraph::addShaderNode(ShaderNode::ShaderNodeType type, const std::string& name) {
    // Factory would create appropriate shader node type
    // This is a placeholder - actual implementation would use node registry
    return 0;
}

ShaderResult ShaderGraph::generateShader(ShaderTarget target) const {
    ShaderResult result;
    // Placeholder - actual implementation would generate shader code
    (void)target;
    return result;
}

void ShaderGraph::setVariant(const std::string& key, const std::variant auto& value) {
    _variants[key] = value;
}

bool ShaderGraph::hasVariant(const std::string& key) const {
    return _variants.find(key) != _variants.end();
}

} // namespace ayt::graph::shader
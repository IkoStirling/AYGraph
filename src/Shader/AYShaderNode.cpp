// AYShaderNode.cpp - Shader node implementation

#include "AYGraph/Node.h"

namespace ayt::graph::shader
{

ShaderNode::ShaderNode(ShaderNodeType type, const std::string& name)
    : _shaderType(type) {
    setName(name);
}

} // namespace ayt::graph::shader
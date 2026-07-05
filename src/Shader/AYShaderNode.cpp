// AYShaderNode.cpp - Shader node implementation

#include "Shader/AYShaderNode.h"

namespace ayt::graph::shader
{

ShaderNode::ShaderNode(ShaderNodeType type, const std::string& name)
    : _shaderType(type) {
    setName(name);
}

} // namespace ayt::graph::shader
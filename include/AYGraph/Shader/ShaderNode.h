#pragma once
// AYGraph/Shader/AYGraph/Shader/ShaderAYGraph/AYGraph/Node.h - Shader node types for AYGraph

#include "AYGraph/Node.h"
#include "AYGraph/Pin.h"

namespace ayt::graph::shader
{

// Shader node base class
class ShaderNode : public Node {
public:
    enum class ShaderNodeType {
        // Basic
        Input,
        Output,
        Constant,
        Property,

        // Math
        Add,
        Subtract,
        Multiply,
        Divide,
        Dot,
        Cross,
        Normalize,

        // Texture
        TextureSample,
        TextureCoordinate,

        // Material
        PBRMetallicRoughness,
        PBREmissive,

        // Special
        SplitVector,
        CombineVector,
        Swizzle
    };

    ShaderNodeType shaderType() const { return _shaderType; }

protected:
    ShaderNode(ShaderNodeType type, const std::string& name);

    ShaderNodeType _shaderType;
};

} // namespace ayt::graph::shader
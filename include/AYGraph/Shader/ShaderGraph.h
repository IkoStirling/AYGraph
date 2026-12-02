#pragma once
// Experimental shader graph declarations.

#include "AYGraph/Graph.h"
#include "AYGraph/Shader/ShaderNode.h"
#include <unordered_map>
#include <string>
#include <variant>

namespace ayt::graph::shader
{

struct UniformInfo {
    std::string name;
    std::string type;
    uint32_t binding = 0;
};

struct TextureInfo {
    std::string name;
    std::string type;
    uint32_t binding = 0;
};

struct ShaderResult {
    std::string vertexShader;
    std::string fragmentShader;
    std::vector<UniformInfo> uniforms;
    std::vector<TextureInfo> textures;
};

enum class ShaderTarget {
    Vulkan,
    OpenGL,
    DirectX,
    Metal
};

using ShaderVariant = std::variant<std::monostate, bool, int, float, std::string>;

// Shader graph (extends Graph)
class ShaderGraph : public Graph {
public:
    // Create shader node
    uint64_t addShaderNode(ShaderNode::ShaderNodeType type, const std::string& name);

    // Generate shader code
    ShaderResult generateShader(ShaderTarget target) const;

    // Variant support
    void setVariant(const std::string& key, const ShaderVariant& value);
    bool hasVariant(const std::string& key) const;

private:
    std::unordered_map<std::string, ShaderVariant> _variants;
};

} // namespace ayt::graph::shader

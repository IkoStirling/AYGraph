#pragma once
// AYShaderAYGraph/Graph.h - Shader-specific graph extension

#include "AYGraph/Graph.h"
#include "AYGraph/Node.h"
#include <unordered_map>
#include <string>
#include <variant>

namespace ayt::graph::shader
{

// Shader generation result
struct ShaderResult {
    std::string vertexShader;
    std::string fragmentShader;
    std::vector<UniformInfo> uniforms;
    std::vector<TextureInfo> textures;
};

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

// Shader graph (extends Graph)
class ShaderGraph : public Graph {
public:
    // Create shader node
    uint64_t addShaderNode(ShaderNode::ShaderNodeType type, const std::string& name);

    // Generate shader code
    ShaderResult generateShader(ShaderTarget target) const;

    // Variant support
    void setVariant(const std::string& key, const std::variant auto& value);
    bool hasVariant(const std::string& key) const;

private:
    std::unordered_map<std::string, std::variant<std::monostate, bool, int, float, std::string>> _variants;
};

enum class ShaderTarget {
    Vulkan,
    OpenGL,
    DirectX,
    Metal
};

} // namespace ayt::graph::shader
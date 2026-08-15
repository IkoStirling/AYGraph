#pragma once
// AYGraph/Pin.h - Pin type and structure for AYGraph

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace ayt::graph
{

// Pin data types
enum class PinType : uint8_t {
    Void,
    Bool,
    Int,
    Float,
    String,
    Vector2,
    Vector3,
    Vector4,
    Matrix3x3,
    Matrix4x4,
    Color,
    Transform,
    Texture,
    Mesh,
    Material,
    AudioBuffer,
    Custom
};

// Pin direction
enum class PinDirection : uint8_t {
    Input,
    Output
};

// Pin definition
struct Pin {
    uint64_t id = 0;
    std::string name;
    PinType type = PinType::Void;
    PinDirection direction = PinDirection::Input;

    // Default value
    std::variant<std::monostate, bool, int, float, std::string> defaultValue;

    // Connection state
    std::vector<uint64_t> connections;

    bool isConnected() const { return !connections.empty(); }
};

// Type utilities
inline const char* pinTypeToString(PinType type) {
    switch (type) {
        case PinType::Void: return "Void";
        case PinType::Bool: return "Bool";
        case PinType::Int: return "Int";
        case PinType::Float: return "Float";
        case PinType::String: return "String";
        case PinType::Vector2: return "Vector2";
        case PinType::Vector3: return "Vector3";
        case PinType::Vector4: return "Vector4";
        case PinType::Matrix3x3: return "Matrix3x3";
        case PinType::Matrix4x4: return "Matrix4x4";
        case PinType::Color: return "Color";
        case PinType::Transform: return "Transform";
        case PinType::Texture: return "Texture";
        case PinType::Mesh: return "Mesh";
        case PinType::Material: return "Material";
        case PinType::AudioBuffer: return "AudioBuffer";
        case PinType::Custom: return "Custom";
        default: return "Unknown";
    }
}

inline PinType pinTypeFromString(const std::string& str) {
    if (str == "Bool") return PinType::Bool;
    if (str == "Int") return PinType::Int;
    if (str == "Float") return PinType::Float;
    if (str == "String") return PinType::String;
    if (str == "Vector2") return PinType::Vector2;
    if (str == "Vector3") return PinType::Vector3;
    if (str == "Vector4") return PinType::Vector4;
    if (str == "Matrix3x3") return PinType::Matrix3x3;
    if (str == "Matrix4x4") return PinType::Matrix4x4;
    if (str == "Color") return PinType::Color;
    if (str == "Transform") return PinType::Transform;
    if (str == "Texture") return PinType::Texture;
    if (str == "Mesh") return PinType::Mesh;
    if (str == "Material") return PinType::Material;
    if (str == "AudioBuffer") return PinType::AudioBuffer;
    if (str == "Custom") return PinType::Custom;
    return PinType::Void;
}

} // namespace ayt::graph
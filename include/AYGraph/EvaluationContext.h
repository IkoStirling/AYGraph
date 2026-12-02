#pragma once
// AYGraph/EvaluationContext.h - Context for node evaluation

#include <AYMath/MathTypes.h>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <string>
#include <variant>

namespace ayt::graph
{

class Node;

// Evaluation context for node execution
struct EvaluationContext {
    // Get input value
    template<typename T>
    T getInput(uint64_t pinId) const;

    // Set output value
    template<typename T>
    void setOutput(uint64_t pinId, const T& value);

    // Check if input exists
    bool hasInput(uint64_t pinId) const { return values.contains(pinId); }

    // Node instance cache
    std::unordered_map<uint64_t, Node*> nodeCache;

    // Error reporting
    std::vector<std::string> errors;

    // Internal storage for values (pinId -> value)
    std::unordered_map<uint64_t, std::variant<std::monostate, bool, int, float,
        std::string, math::FVector3, math::FVector4>> values;
};

template<typename T>
T EvaluationContext::getInput(uint64_t pinId) const {
    auto it = values.find(pinId);
    if (it != values.end()) {
        if (auto pval = std::get_if<T>(&it->second)) {
            return *pval;
        }
    }
    return T{};
}

template<typename T>
void EvaluationContext::setOutput(uint64_t pinId, const T& value) {
    values[pinId] = value;
}

} // namespace ayt::graph

#pragma once
// AYGraph/Node.h - Node base class for AYGraph

#include "AYGraph/Pin.h"
#include "AYGraph/Edge.h"
#include <cstdint>
#include <string>
#include <vector>
#include <span>

namespace ayt::graph
{

struct EvaluationContext;

// Node base class
class Node {
public:
    virtual ~Node() = default;

    // Metadata
    uint64_t id() const { return _id; }
    std::string name() const { return _name; }
    void setName(const std::string& name) { _name = name; }

    // Pins
    std::span<const Pin> inputs() const { return _inputs; }
    std::span<const Pin> outputs() const { return _outputs; }

    Pin* getInput(const std::string& name);
    Pin* getOutput(const std::string& name);

protected:
    // Register a pin and return its runtime ID for use in EvaluationContext.
    uint64_t addInput(Pin pin);
    uint64_t addOutput(Pin pin);

    // Evaluation (subclass implements)
    virtual void evaluate(EvaluationContext& ctx) = 0;

    uint64_t _id = 0;
    std::string _name;
    std::vector<Pin> _inputs;
    std::vector<Pin> _outputs;
};

} // namespace ayt::graph

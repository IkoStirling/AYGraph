// AYNode.cpp - Node base class implementation

#include "AYGraph/Node.h"
#include "AYGraph/EvaluationContext.h"

namespace ayt::graph
{

Pin* Node::getInput(const std::string& name) {
    for (auto& pin : _inputs) {
        if (pin.name == name) {
            return &pin;
        }
    }
    return nullptr;
}

Pin* Node::getOutput(const std::string& name) {
    for (auto& pin : _outputs) {
        if (pin.name == name) {
            return &pin;
        }
    }
    return nullptr;
}

void Node::addInput(Pin pin) {
    _inputs.push_back(pin);
}

void Node::addOutput(Pin pin) {
    _outputs.push_back(pin);
}

} // namespace ayt::graph
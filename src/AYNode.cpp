// AYNode.cpp - Node base class implementation

#include "AYGraph/Node.h"

#include <atomic>
#include <utility>

namespace ayt::graph
{
namespace
{
std::atomic<uint64_t> nextPinId{1};
}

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

uint64_t Node::addInput(Pin pin) {
    pin.id = nextPinId.fetch_add(1, std::memory_order_relaxed);
    pin.direction = PinDirection::Input;
    _inputs.push_back(std::move(pin));
    return _inputs.back().id;
}

uint64_t Node::addOutput(Pin pin) {
    pin.id = nextPinId.fetch_add(1, std::memory_order_relaxed);
    pin.direction = PinDirection::Output;
    _outputs.push_back(std::move(pin));
    return _outputs.back().id;
}

} // namespace ayt::graph

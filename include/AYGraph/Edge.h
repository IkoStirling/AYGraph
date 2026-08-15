#pragma once
// AYGraph/Edge.h - Connection structure for AYGraph

#include <cstdint>

namespace ayt::graph
{

// Connection between two pins
struct Edge {
    uint64_t id = 0;
    uint64_t fromNode = 0;   // Source node ID
    uint64_t fromPin = 0;    // Source pin ID
    uint64_t toNode = 0;      // Target node ID
    uint64_t toPin = 0;      // Target pin ID

    bool isValid() const {
        return fromNode != 0 && toNode != 0 && fromPin != 0 && toPin != 0;
    }
};

} // namespace ayt::graph
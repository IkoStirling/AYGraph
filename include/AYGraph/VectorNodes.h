#pragma once
// AYGraph/VectorNodes.h - Vector operation nodes for AYGraph

#include "AYGraph/Node.h"
#include "AYGraph/Pin.h"

namespace ayt::graph
{

// Split Vector3 node: in (Vector3) → x (Float), y (Float), z (Float)
class SplitVectorNode : public Node {
public:
    SplitVectorNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _in = 0;
    uint64_t _x = 0;
    uint64_t _y = 0;
    uint64_t _z = 0;
};

// Combine Vector3 node: x (Float), y (Float), z (Float) → out (Vector3)
class CombineVectorNode : public Node {
public:
    CombineVectorNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _x = 0;
    uint64_t _y = 0;
    uint64_t _z = 0;
    uint64_t _out = 0;
};

// Unconfigured Swizzle node: in (Vector4) → out (Vector4) in component order.
class SwizzleNode : public Node {
public:
    SwizzleNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _in = 0;
    uint64_t _out = 0;
};

} // namespace ayt::graph

#pragma once
// AYGraph/MathNodes.h - Math operation nodes for AYGraph

#include "AYGraph/Node.h"
#include "AYGraph/Pin.h"

namespace ayt::graph
{

// Addition node: inA (Float), inB (Float) → out (Float)
class AddNode : public Node {
public:
    AddNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _inA = 0;
    uint64_t _inB = 0;
    uint64_t _out = 0;
};

// Multiply node: inA (Float), inB (Float) → out (Float)
class MultiplyNode : public Node {
public:
    MultiplyNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _inA = 0;
    uint64_t _inB = 0;
    uint64_t _out = 0;
};

// Divide node: inA (Float), inB (Float) → out (Float)
class DivideNode : public Node {
public:
    DivideNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _inA = 0;
    uint64_t _inB = 0;
    uint64_t _out = 0;
};

// Subtract node: inA (Float), inB (Float) → out (Float)
class SubtractNode : public Node {
public:
    SubtractNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _inA = 0;
    uint64_t _inB = 0;
    uint64_t _out = 0;
};

// Clamp node: input (Float), min (Float), max (Float) → output (Float)
class ClampNode : public Node {
public:
    ClampNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _input = 0;
    uint64_t _min = 0;
    uint64_t _max = 0;
    uint64_t _output = 0;
};

// Lerp node: a (Float), b (Float), t (Float) → output (Float)
class LerpNode : public Node {
public:
    LerpNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _a = 0;
    uint64_t _b = 0;
    uint64_t _t = 0;
    uint64_t _output = 0;
};

// Sqrt node: input (Float) → output (Float)
class SqrtNode : public Node {
public:
    SqrtNode();

    void evaluate(EvaluationContext& ctx) override;

private:
    uint64_t _input = 0;
    uint64_t _output = 0;
};

} // namespace ayt::graph
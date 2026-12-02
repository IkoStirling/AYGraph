// AYMathNodes.cpp - Math operation nodes implementation

#include "AYGraph/MathNodes.h"
#include "AYGraph/EvaluationContext.h"
#include <cmath>

namespace ayt::graph
{

AddNode::AddNode() {
    setName("Add");

    _inA = addInput({.name = "inA", .type = PinType::Float});

    _inB = addInput({.name = "inB", .type = PinType::Float});

    _out = addOutput({.name = "out", .type = PinType::Float});
}

void AddNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_inA);
    float b = ctx.getInput<float>(_inB);
    ctx.setOutput<float>(_out, a + b);
}

MultiplyNode::MultiplyNode() {
    setName("Multiply");

    _inA = addInput({.name = "inA", .type = PinType::Float});

    _inB = addInput({.name = "inB", .type = PinType::Float});

    _out = addOutput({.name = "out", .type = PinType::Float});
}

void MultiplyNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_inA);
    float b = ctx.getInput<float>(_inB);
    ctx.setOutput<float>(_out, a * b);
}

DivideNode::DivideNode() {
    setName("Divide");

    _inA = addInput({.name = "inA", .type = PinType::Float});

    _inB = addInput({.name = "inB", .type = PinType::Float});

    _out = addOutput({.name = "out", .type = PinType::Float});
}

void DivideNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_inA);
    float b = ctx.getInput<float>(_inB);
    ctx.setOutput<float>(_out, (b != 0.0f) ? a / b : 0.0f);
}

SubtractNode::SubtractNode() {
    setName("Subtract");

    _inA = addInput({.name = "inA", .type = PinType::Float});

    _inB = addInput({.name = "inB", .type = PinType::Float});

    _out = addOutput({.name = "out", .type = PinType::Float});
}

void SubtractNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_inA);
    float b = ctx.getInput<float>(_inB);
    ctx.setOutput<float>(_out, a - b);
}

ClampNode::ClampNode() {
    setName("Clamp");

    _input = addInput({.name = "input", .type = PinType::Float});

    _min = addInput({.name = "min", .type = PinType::Float});

    _max = addInput({.name = "max", .type = PinType::Float});

    _output = addOutput({.name = "output", .type = PinType::Float});
}

void ClampNode::evaluate(EvaluationContext& ctx) {
    float v = ctx.getInput<float>(_input);
    float mn = ctx.getInput<float>(_min);
    float mx = ctx.getInput<float>(_max);
    float result = (v < mn) ? mn : (v > mx) ? mx : v;
    ctx.setOutput<float>(_output, result);
}

LerpNode::LerpNode() {
    setName("Lerp");

    _a = addInput({.name = "a", .type = PinType::Float});

    _b = addInput({.name = "b", .type = PinType::Float});

    _t = addInput({.name = "t", .type = PinType::Float});

    _output = addOutput({.name = "output", .type = PinType::Float});
}

void LerpNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_a);
    float b = ctx.getInput<float>(_b);
    float t = ctx.getInput<float>(_t);
    ctx.setOutput<float>(_output, a + t * (b - a));
}

SqrtNode::SqrtNode() {
    setName("Sqrt");

    _input = addInput({.name = "input", .type = PinType::Float});

    _output = addOutput({.name = "output", .type = PinType::Float});
}

void SqrtNode::evaluate(EvaluationContext& ctx) {
    float v = ctx.getInput<float>(_input);
    ctx.setOutput<float>(_output, (v >= 0.0f) ? std::sqrt(v) : 0.0f);
}

} // namespace ayt::graph

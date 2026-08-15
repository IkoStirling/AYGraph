// AYMathNodes.cpp - Math operation nodes implementation

#include "AYGraph/MathNodes.h"
#include "AYGraph/EvaluationContext.h"
#include <cmath>

namespace ayt::graph
{

AddNode::AddNode() {
    setName("Add");

    Pin inA;
    inA.name = "inA";
    inA.type = PinType::Float;
    inA.direction = PinDirection::Input;
    addInput(inA);
    _inA = inA.id;

    Pin inB;
    inB.name = "inB";
    inB.type = PinType::Float;
    inB.direction = PinDirection::Input;
    addInput(inB);
    _inB = inB.id;

    Pin out;
    out.name = "out";
    out.type = PinType::Float;
    out.direction = PinDirection::Output;
    addOutput(out);
    _out = out.id;
}

void AddNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_inA);
    float b = ctx.getInput<float>(_inB);
    ctx.setOutput<float>(_out, a + b);
}

MultiplyNode::MultiplyNode() {
    setName("Multiply");

    Pin inA;
    inA.name = "inA";
    inA.type = PinType::Float;
    inA.direction = PinDirection::Input;
    addInput(inA);
    _inA = inA.id;

    Pin inB;
    inB.name = "inB";
    inB.type = PinType::Float;
    inB.direction = PinDirection::Input;
    addInput(inB);
    _inB = inB.id;

    Pin out;
    out.name = "out";
    out.type = PinType::Float;
    out.direction = PinDirection::Output;
    addOutput(out);
    _out = out.id;
}

void MultiplyNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_inA);
    float b = ctx.getInput<float>(_inB);
    ctx.setOutput<float>(_out, a * b);
}

DivideNode::DivideNode() {
    setName("Divide");

    Pin inA;
    inA.name = "inA";
    inA.type = PinType::Float;
    inA.direction = PinDirection::Input;
    addInput(inA);
    _inA = inA.id;

    Pin inB;
    inB.name = "inB";
    inB.type = PinType::Float;
    inB.direction = PinDirection::Input;
    addInput(inB);
    _inB = inB.id;

    Pin out;
    out.name = "out";
    out.type = PinType::Float;
    out.direction = PinDirection::Output;
    addOutput(out);
    _out = out.id;
}

void DivideNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_inA);
    float b = ctx.getInput<float>(_inB);
    ctx.setOutput<float>(_out, (b != 0.0f) ? a / b : 0.0f);
}

SubtractNode::SubtractNode() {
    setName("Subtract");

    Pin inA;
    inA.name = "inA";
    inA.type = PinType::Float;
    inA.direction = PinDirection::Input;
    addInput(inA);
    _inA = inA.id;

    Pin inB;
    inB.name = "inB";
    inB.type = PinType::Float;
    inB.direction = PinDirection::Input;
    addInput(inB);
    _inB = inB.id;

    Pin out;
    out.name = "out";
    out.type = PinType::Float;
    out.direction = PinDirection::Output;
    addOutput(out);
    _out = out.id;
}

void SubtractNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_inA);
    float b = ctx.getInput<float>(_inB);
    ctx.setOutput<float>(_out, a - b);
}

ClampNode::ClampNode() {
    setName("Clamp");

    Pin input;
    input.name = "input";
    input.type = PinType::Float;
    input.direction = PinDirection::Input;
    addInput(input);
    _input = input.id;

    Pin min;
    min.name = "min";
    min.type = PinType::Float;
    min.direction = PinDirection::Input;
    addInput(min);
    _min = min.id;

    Pin max;
    max.name = "max";
    max.type = PinType::Float;
    max.direction = PinDirection::Input;
    addInput(max);
    _max = max.id;

    Pin output;
    output.name = "output";
    output.type = PinType::Float;
    output.direction = PinDirection::Output;
    addOutput(output);
    _output = output.id;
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

    Pin a;
    a.name = "a";
    a.type = PinType::Float;
    a.direction = PinDirection::Input;
    addInput(a);
    _a = a.id;

    Pin b;
    b.name = "b";
    b.type = PinType::Float;
    b.direction = PinDirection::Input;
    addInput(b);
    _b = b.id;

    Pin t;
    t.name = "t";
    t.type = PinType::Float;
    t.direction = PinDirection::Input;
    addInput(t);
    _t = t.id;

    Pin output;
    output.name = "output";
    output.type = PinType::Float;
    output.direction = PinDirection::Output;
    addOutput(output);
    _output = output.id;
}

void LerpNode::evaluate(EvaluationContext& ctx) {
    float a = ctx.getInput<float>(_a);
    float b = ctx.getInput<float>(_b);
    float t = ctx.getInput<float>(_t);
    ctx.setOutput<float>(_output, a + t * (b - a));
}

SqrtNode::SqrtNode() {
    setName("Sqrt");

    Pin input;
    input.name = "input";
    input.type = PinType::Float;
    input.direction = PinDirection::Input;
    addInput(input);
    _input = input.id;

    Pin output;
    output.name = "output";
    output.type = PinType::Float;
    output.direction = PinDirection::Output;
    addOutput(output);
    _output = output.id;
}

void SqrtNode::evaluate(EvaluationContext& ctx) {
    float v = ctx.getInput<float>(_input);
    ctx.setOutput<float>(_output, (v >= 0.0f) ? std::sqrt(v) : 0.0f);
}

} // namespace ayt::graph

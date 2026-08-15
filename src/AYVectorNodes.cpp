// AYVectorNodes.cpp - Vector operation nodes implementation

#include "AYGraph/VectorNodes.h"
#include "AYGraph/EvaluationContext.h"

namespace ayt::graph
{

SplitVectorNode::SplitVectorNode() {
    setName("SplitVector");

    Pin in;
    in.name = "in";
    in.type = PinType::Vector3;
    in.direction = PinDirection::Input;
    addInput(in);
    _in = in.id;

    Pin x;
    x.name = "x";
    x.type = PinType::Float;
    x.direction = PinDirection::Output;
    addOutput(x);
    _x = x.id;

    Pin y;
    y.name = "y";
    y.type = PinType::Float;
    y.direction = PinDirection::Output;
    addOutput(y);
    _y = y.id;

    Pin z;
    z.name = "z";
    z.type = PinType::Float;
    z.direction = PinDirection::Output;
    addOutput(z);
    _z = z.id;
}

void SplitVectorNode::evaluate(EvaluationContext& ctx) {
    // Note: In actual implementation, would use ayt::Vector3 from AYMath
    // This is a placeholder using raw float storage
    float x = ctx.getInput<float>(_x);
    float y = ctx.getInput<float>(_y);
    float z = ctx.getInput<float>(_z);
    // Would reconstruct vector and split components
    (void)x; (void)y; (void)z;  // suppress warnings
}

CombineVectorNode::CombineVectorNode() {
    setName("CombineVector");

    Pin x;
    x.name = "x";
    x.type = PinType::Float;
    x.direction = PinDirection::Input;
    addInput(x);
    _x = x.id;

    Pin y;
    y.name = "y";
    y.type = PinType::Float;
    y.direction = PinDirection::Input;
    addInput(y);
    _y = y.id;

    Pin z;
    z.name = "z";
    z.type = PinType::Float;
    z.direction = PinDirection::Input;
    addInput(z);
    _z = z.id;

    Pin out;
    out.name = "out";
    out.type = PinType::Vector3;
    out.direction = PinDirection::Output;
    addOutput(out);
    _out = out.id;
}

void CombineVectorNode::evaluate(EvaluationContext& ctx) {
    // Note: In actual implementation, would use ayt::Vector3 from AYMath
    float x = ctx.getInput<float>(_x);
    float y = ctx.getInput<float>(_y);
    float z = ctx.getInput<float>(_z);
    (void)x; (void)y; (void)z;  // suppress warnings
}

SwizzleNode::SwizzleNode() {
    setName("Swizzle");

    Pin in;
    in.name = "in";
    in.type = PinType::Vector4;
    in.direction = PinDirection::Input;
    addInput(in);
    _in = in.id;

    Pin out;
    out.name = "out";
    out.type = PinType::Vector4;
    out.direction = PinDirection::Output;
    addOutput(out);
    _out = out.id;
}

void SwizzleNode::evaluate(EvaluationContext& ctx) {
    float v = ctx.getInput<float>(_in);
    ctx.setOutput<float>(_out, v);
}

} // namespace ayt::graph
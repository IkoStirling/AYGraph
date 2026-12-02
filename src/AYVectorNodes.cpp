// AYVectorNodes.cpp - Vector operation nodes implementation

#include "AYGraph/VectorNodes.h"
#include "AYGraph/EvaluationContext.h"

namespace ayt::graph
{

SplitVectorNode::SplitVectorNode() {
    setName("SplitVector");

    _in = addInput({.name = "in", .type = PinType::Vector3});

    _x = addOutput({.name = "x", .type = PinType::Float});

    _y = addOutput({.name = "y", .type = PinType::Float});

    _z = addOutput({.name = "z", .type = PinType::Float});
}

void SplitVectorNode::evaluate(EvaluationContext& ctx) {
    const auto value = ctx.getInput<math::FVector3>(_in);
    ctx.setOutput(_x, value.x);
    ctx.setOutput(_y, value.y);
    ctx.setOutput(_z, value.z);
}

CombineVectorNode::CombineVectorNode() {
    setName("CombineVector");

    _x = addInput({.name = "x", .type = PinType::Float});

    _y = addInput({.name = "y", .type = PinType::Float});

    _z = addInput({.name = "z", .type = PinType::Float});

    _out = addOutput({.name = "out", .type = PinType::Vector3});
}

void CombineVectorNode::evaluate(EvaluationContext& ctx) {
    ctx.setOutput(_out, math::FVector3{
        ctx.getInput<float>(_x), ctx.getInput<float>(_y), ctx.getInput<float>(_z)});
}

SwizzleNode::SwizzleNode() {
    setName("Swizzle");

    _in = addInput({.name = "in", .type = PinType::Vector4});

    _out = addOutput({.name = "out", .type = PinType::Vector4});
}

void SwizzleNode::evaluate(EvaluationContext& ctx) {
    ctx.setOutput(_out, ctx.getInput<math::FVector4>(_in));
}

} // namespace ayt::graph

# AYGraph

AYGraph 是可创作的有向图框架，当前包含通用节点/引脚/边模型、数学节点、ShaderGraph 和基于 AYAudio 的 AudioGraph。

## 公开接口

```cpp
#include <AYGraph/Graph.h>
#include <AYGraph/Node.h>
#include <AYGraph/MathNodes.h>
#include <AYGraph/VectorNodes.h>
#include <AYGraph/EvaluationContext.h>
#include <AYGraph/AudioGraph.h>
#include <AYGraph/Shader/ShaderGraph.h>
```

本模块当前没有聚合入口头文件；公开头位于 `include/AYGraph/`。

数学和向量节点通过 `AYGraph` 目标链接。使用公开引脚 ID 将输入写入 `EvaluationContext`，调用节点的 `evaluate` 后按输出引脚读取结果。SplitVector 与 CombineVector 使用 `ayt::math::FVector3`。

## 依赖

- AYCore、AYAudio、AYSerializer、AYIO、AYEntity、AYMath
- AYTest（仅测试）

AudioGraph 的职责边界和后续领域扩展见 [design.md](design.md)。

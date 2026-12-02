# AYGraph

AYGraph 提供基于 AYAudio 的音频控制图，以及独立求值的数学和向量节点。

## 公开接口

```cpp
#include <AYGraph/Node.h>
#include <AYGraph/MathNodes.h>
#include <AYGraph/VectorNodes.h>
#include <AYGraph/EvaluationContext.h>
#include <AYGraph/AudioGraph.h>
#include <AYGraph/AudioGraphIO.h>
#include <AYGraph/AudioGraphRuntime.h>
```

本模块当前没有聚合入口头文件；公开头位于 `include/AYGraph/`。

数学和向量节点通过 `AYGraph` 目标链接。使用公开引脚 ID 将输入写入 `EvaluationContext`，调用节点的 `evaluate` 后按输出引脚读取结果。SplitVector 与 CombineVector 使用 `ayt::math::FVector3`。

## 依赖

- AYCore、AYAudio、AYSerializer、AYIO、AYEntity、AYMath
- AYTest（仅测试）

AudioGraph 的职责边界和后续领域扩展见 [design.md](design.md)。

通用 `Graph` 与 `ShaderGraph` 是实验原型。音频控制图及数学和向量节点由
`AYGraph` 构建目标提供。着色器源码和发布流程由 AYShader 提供。

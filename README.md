# AYGraph

AYGraph 是可创作的有向图框架，当前包含通用节点/引脚/边模型、数学节点、ShaderGraph 和基于 AYAudio 的 AudioGraph。

## 公开接口

```cpp
#include <AYGraph/Graph.h>
#include <AYGraph/Node.h>
#include <AYGraph/AudioGraph.h>
#include <AYGraph/Shader/ShaderGraph.h>
```

本模块当前没有聚合入口头文件；公开头位于 `include/AYGraph/`。

## 依赖

- AYCore、AYAudio、AYSerializer、AYIO、AYEntity
- AYTest（仅测试）

AudioGraph 的职责边界和后续领域扩展见 [design.md](design.md)。

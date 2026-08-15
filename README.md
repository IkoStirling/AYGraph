# AYGraph

通用节点图框架，支持 Shader/Audio/Animation 等多种应用。

## 概述

- 节点（Node）和引脚（Pin）的数据流计算
- 连接（Edge）管理
- 拓扑排序与求值
- 序列化与反序列化

## 依赖

- AYSerializer（序列化）

注：AYTest 仅用于单元测试，非运行时依赖。

## 核心概念

```
Graph
├── Nodes（节点）
│   ├── InputPin / OutputPin（引脚）
│   └── evaluate()（求值）
└── Edges（连接）
```

## 核心接口

### Graph

| 方法 | 说明 |
|------|------|
| `addNode(node)` | 添加节点 |
| `removeNode(node)` | 移除节点 |
| `addEdge(from, to)` | 添加连接 |
| `removeEdge(edge)` | 移除连接 |
| `topologicalSort()` | 拓扑排序 |
| `evaluate()` | 求值整个图 |
| `serialize()` | 序列化 |
| `deserialize()` | 反序列化 |

### Node

| 方法 | 说明 |
|------|------|
| `addInputPin(name, type)` | 添加输入引脚 |
| `addOutputPin(name, type)` | 添加输出引脚 |
| `evaluate()` | 求值 |

### Pin

| 方法 | 说明 |
|------|------|
| `getValue()` | 获取值 |
| `setValue(value)` | 设置值 |

## 使用示例

```cpp
#include <AYGraph/Graph.h>

// 创建图
Graph graph;

// 添加节点
auto* nodeA = graph.addNode<ComputeNode>("A");
auto* nodeB = graph.addNode<ComputeNode>("B");

// 添加引脚
nodeA->addOutputPin("result", PinType::Float);
nodeB->addInputPin("input", PinType::Float);

// 连接
graph.addEdge(nodeA->getOutputPin("result"), nodeB->getInputPin("input"));

// 求值
graph.evaluate();

// 序列化
graph.serialize(serializer);
```

## 文件结构

```
AYGraph/
├── include/AYGraph/
│   ├── AYGraph/Graph.h
│   ├── AYGraph/Graph.h
│   ├── AYGraph/Node.h
│   ├── AYGraph/Pin.h
│   └── AYGraph/Edge.h
└── src/
    └── Graph.cpp
```
# AYGraph Design

## 1. 概述

AYGraph 是 AY Engine 的**通用节点图框架**，负责：
- 节点（Node）和引脚（Pin）的数据流计算
- 连接（Edge）管理
- 拓扑排序与求值
- 序列化与反序列化
- 可视化编辑支持（预留）

### 1.1 设计目标

- **通用性**：不绑定特定领域，支持 Shader/Audio/Animation 等多种应用
- **数据流**：节点通过引脚传递数据，类 DAG 结构
- **可扩展**：节点类型可自由扩展
- **可序列化**：保存/加载图结构

### 1.2 在引擎中的位置

```
┌─────────────────────────────────────────────────────────────────┐
│                        Game Engine                               │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  ┌─────────┐  ┌─────────┐  ┌─────────┐  ┌─────────┐  ┌─────────┐│
│  │AYShader │  │AYAudio  │  │AYAnimation│  │AYPhysics │  │AYUI     ││
│  │ (Shader)│  │ (Audio) │  │ (Anim)   │  │ (Physics)│  │ (UI)    ││
│  └────┬────┘  └────┬────┘  └────┬────┘  └────┬────┘  └────┬────┘│
│       │            │            │            │            │      │
│       │    ┌────────┴────────────┴────────────┴────────┐ │      │
│       │    │                                             │ │      │
│       └────┼─────────────────┬───────────────────────────┘ │      │
│            │                 │                             │      │
│            └─────────────────▼─────────────────────────────┘      │
│                         ┌──────────┐                           │
│                         │  AYGraph │                           │
│                         │ (通用图)  │                           │
│                         └──────────┘                           │
└─────────────────────────────────────────────────────────────────┘

AYShader ──► AYGraph ──► ShaderGraph（专用扩展）
AYAudio  ──► AYGraph ──► AudioGraph（专用扩展）
AYAnimation ─► AYGraph ──► AnimGraph（专用扩展）
```

---

## 2. 核心概念

### 2.1 节点图架构

```
┌─────────────────────────────────────────────────────────────┐
│                         Graph                               │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│  ┌─────────────────────────────────────────────────────┐   │
│  │                   Nodes (节点)                       │   │
│  │                                                      │   │
│  │  ┌─────────┐  ┌─────────┐  ┌─────────┐            │   │
│  │  │  NodeA │  │  NodeB │  │  NodeC │            │   │
│  │  │ [in]   │──│[out]   │  │ [in]   │            │   │
│  │  │[out]   │──│[in]    │  │[out]   │            │   │
│  │  └─────────┘  └─────────┘  └─────────┘            │   │
│  │                                                      │   │
│  └─────────────────────────────────────────────────────┘   │
│                                                              │
│  ┌─────────────────────────────────────────────────────┐   │
│  │                 Pins (引脚)                          │   │
│  │                                                      │   │
│  │  NodeA.out ──────► NodeB.in                          │   │
│  │                   │                                   │   │
│  │                   ▼                                   │   │
│  │               NodeC.in                               │   │
│  │                                                      │   │
│  └─────────────────────────────────────────────────────┘   │
│                                                              │
│  ┌─────────────────────────────────────────────────────┐   │
│  │                 Edges (连接)                         │   │
│  │                                                      │   │
│  │  Edge { from: NodeA.out, to: NodeB.in }              │   │
│  │  Edge { from: NodeB.out, to: NodeC.in }              │   │
│  │                                                      │   │
│  └─────────────────────────────────────────────────────┘   │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### 2.2 数据流模型

```
节点求值顺序（拓扑排序）：
1. 读取外部输入
2. 按依赖顺序执行节点
3. 节点输出写入引脚
4. 通过边传递到下游节点
5. 重复直到所有节点完成

示例：
InputNode → ProcessNode → OutputNode
  │              │
  └──────────────┘ (无环)
```

---

## 3. 核心接口

### 3.1 Pin (引脚)

```cpp
// 引脚类型
enum class PinType {
    Void,
    Bool, Int, Float, String,
    Vector2, Vector3, Vector4,
    Matrix3x3, Matrix4x4,
    Color, Transform,
    Texture, Mesh, Material,
    AudioBuffer,
    Custom  // 可扩展
};

// 引脚方向
enum class PinDirection {
    Input,
    Output
};

// 引脚定义
struct Pin {
    uint64_t id;
    std::string name;
    PinType type;
    PinDirection direction;

    // 默认值
    std::variant<std::monostate, bool, int, float, std::string,
                 FVector2, FVector3, FVector4, FMatrix, FColor> defaultValue;

    // 连接状态
    bool isConnected() const { return !m_connections.empty(); }
    std::vector<uint64_t> m_connections;  // 连接的 Edge IDs
};
```

### 3.2 Node (节点)

```cpp
// 节点基类
class Node {
public:
    virtual ~Node() = default;

    // 元数据
    uint64_t id() const { return m_id; }
    std::string name() const { return m_name; }
    void setName(const std::string& name) { m_name = name; }

    // 引脚
    std::span<const Pin> inputs() const { return m_inputs; }
    std::span<const Pin> outputs() const { return m_outputs; }

    Pin* getInput(const std::string& name);
    Pin* getOutput(const std::string& name);

protected:
    // 子类构造时添加引脚
    void addInput(Pin pin);
    void addOutput(Pin pin);

    // 求值（子类实现）
    virtual void evaluate(EvaluationContext& ctx) = 0;

    uint64_t m_id;
    std::string m_name;
    std::vector<Pin> m_inputs;
    std::vector<Pin> m_outputs;
};

// 求值上下文
struct EvaluationContext {
    // 获取输入值
    template<typename T>
    T getInput(uint64_t pinId) const;

    // 设置输出值
    template<typename T>
    void setOutput(uint64_t pinId, const T& value);

    // 节点实例缓存（避免重复构造）
    std::unordered_map<uint64_t, Node*> m_nodeCache;

    // 错误报告
    std::vector<std::string> errors;
};
```

### 3.3 Edge (连接)

```cpp
// 连接
struct Edge {
    uint64_t id;
    uint64_t fromNode;     // 源节点 ID
    uint64_t fromPin;      // 源引脚 ID
    uint64_t toNode;       // 目标节点 ID
    uint64_t toPin;        // 目标引脚 ID

    // 类型检查
    bool isValid() const;
};
```

### 3.4 Graph (图)

```cpp
class Graph {
public:
    // ========== 节点管理 ==========

    uint64_t addNode(std::unique_ptr<Node> node);
    void removeNode(uint64_t nodeId);
    Node* getNode(uint64_t nodeId) const;

    template<typename T>
    T* getNode(uint64_t nodeId) const {
        return dynamic_cast<T*>(getNode(nodeId));
    }

    std::span<Node* const> getAllNodes() const { return m_nodes; }

    // ========== 连接管理 ==========

    uint64_t connect(uint64_t fromNode, uint64_t fromPin,
                     uint64_t toNode, uint64_t toPin);
    void disconnect(uint64_t edgeId);
    void disconnectNode(uint64_t nodeId);  // 断开节点所有连接

    std::span<const Edge> getEdges() const { return m_edges; }
    std::vector<uint64_t> getEdges(uint64_t pinId) const;

    // ========== 求值 ==========

    // 拓扑排序
    std::vector<uint64_t> getExecutionOrder() const;

    // 求值（按拓扑顺序）
    void evaluate(EvaluationContext& ctx);

    // ========== 序列化 ==========

    void saveToJSON(JSON& json) const;
    void loadFromJSON(const JSON& json);

    // ========== 查询 ==========

    bool hasCycle() const;  // 检测环（无效）
    size_t nodeCount() const { return m_nodes.size(); }
    size_t edgeCount() const { return m_edges.size(); }

private:
    uint64_t m_nextNodeId = 1;
    uint64_t m_nextEdgeId = 1;

    std::vector<std::unique_ptr<Node>> m_nodes;
    std::unordered_map<uint64_t, Node*> m_nodeMap;  // id → Node*
    std::vector<Edge> m_edges;
};
```

---

## 4. 内置节点类型

### 4.1 基础节点

```cpp
// 输入节点（无输入引脚）
class InputNode : public Node {
public:
    InputNode(const std::string& name, Pin output);

    void evaluate(EvaluationContext& ctx) override {
        // 输出值来自外部设置
    }

    void setValue(const std::variant auto& value) { m_value = value; }

private:
    std::variant auto m_value;
};

// 输出节点（无输出引脚）
class OutputNode : public Node {
public:
    OutputNode(const std::string& name, Pin input);

    void evaluate(EvaluationContext& ctx) override {
        // 读取输入值，输出到外部
    }

    auto getValue() const { return m_value; }

private:
    std::variant auto m_value;
};

// 常量节点
class ConstantNode : public Node {
public:
    ConstantNode(PinType type, std::variant auto value);

    void evaluate(EvaluationContext& ctx) override {
        ctx.setOutput(m_outputPin, m_value);
    }

private:
    uint64_t m_outputPin;
    std::variant auto m_value;
};
```

### 4.2 数学节点

```cpp
// 数学运算节点
class AddNode : public Node {
public:
    AddNode();  // inA (Float), inB (Float) → out (Float)

    void evaluate(EvaluationContext& ctx) override {
        float a = ctx.getInput<float>(m_inA);
        float b = ctx.getInput<float>(m_inB);
        ctx.setOutput<float>(m_out, a + b);
    }

private:
    uint64_t m_inA, m_inB, m_out;
};

class MultiplyNode : public Node { /* ... */ };
class DivideNode : public Node { /* ... */ };
class ClampNode : public Node { /* ... */ };
class LerpNode : public Node { /* ... */ };
class SqrtNode : public Node { /* ... */ };
```

### 4.3 向量节点

```cpp
class SplitVectorNode : public Node {
    // in: Vector3 → out: (Float x, Float y, Float z)
};

class CombineVectorNode : public Node {
    // in: (Float x, Float y, Float z) → out: Vector3
};

class SwizzleNode : public Node {
    // in: Vector4 → out: Vector2/Vector3/Vector4 (选择分量)
};
```

---

## 5. AYShader 专用扩展

### 5.1 ShaderNode

```cpp
// Shader 节点基类
class ShaderNode : public Node {
public:
    enum class ShaderNodeType {
        // 基础
        Input, Output, Constant, Property,

        // 数学
        Add, Subtract, Multiply, Divide, Dot, Cross, Normalize,

        // 纹理
        TextureSample, TextureCoordinate,

        // 材质
        PBRMetallicRoughness, PBREmissive,

        // 特殊
        SplitVector, CombineVector, Swizzle
    };

    ShaderNodeType shaderType() const { return m_shaderType; }

protected:
    ShaderNode(ShaderNodeType type, const std::string& name)
        : m_shaderType(type) { setName(name); }

    ShaderNodeType m_shaderType;
};

// Shader 图
class ShaderGraph : public Graph {
public:
    // 创建 Shader 节点
    uint64_t addShaderNode(ShaderNodeType type, const std::string& name);

    // 生成 Shader 代码
    ShaderResult generateShader(ShaderTarget target) const;

    // Variant 支持
    void setVariant(const std::string& key, const Variant& value);
    bool hasVariant(const std::string& key) const;

private:
    std::unordered_map<std::string, Variant> m_variants;
};
```

### 5.2 Shader 求值

```cpp
// Shader 生成结果
struct ShaderResult {
    std::string vertexShader;
    std::string fragmentShader;
    std::vector<UniformInfo> uniforms;
    std::vector<TextureInfo> textures;
};

// 求值过程（用于中间检查）
class ShaderEvaluationContext : public EvaluationContext {
    // 扩展：获取 Shader 相关元数据
    ShaderTarget m_target;
    std::unordered_map<std::string, Variant> m_variants;
};
```

---

## 6. 序列化

### 6.1 JSON 格式

```json
{
    "version": 1,
    "nodes": [
        {
            "id": 1,
            "type": "Input",
            "name": "BaseColor",
            "pins": [
                { "id": 101, "name": "out", "type": "Vector4" }
            ]
        },
        {
            "id": 2,
            "type": "PBRMetallicRoughness",
            "name": "PBR",
            "pins": [
                { "id": 201, "name": "baseColor", "type": "Vector4" },
                { "id": 202, "name": "metallic", "type": "Float" },
                { "id": 203, "name": "roughness", "type": "Float" }
            ]
        }
    ],
    "edges": [
        { "id": 1, "fromNode": 1, "fromPin": 101, "toNode": 2, "toPin": 201 }
    ],
    "variants": {
        "quality": "high"
    }
}
```

### 6.2 保存/加载

```cpp
class Graph {
    void saveToFile(const std::string& path) const {
        JSON json;
        saveToJSON(json);
        AYIO::File::write(path, json.dump(2));
    }

    static std::unique_ptr<Graph> loadFromFile(const std::string& path) {
        auto json = JSON::parse(AYIO::File::read(path));
        auto graph = std::make_unique<Graph>();
        graph->loadFromJSON(json);
        return graph;
    }
};
```

---

## 7. 可视化编辑支持（预留）

### 7.1 节点位置

```cpp
// 编辑时需要节点位置信息
struct NodeLayout {
    uint64_t nodeId;
    float x, y;           // 节点位置
    float width, height;  // 节点大小
};

// 扩展 JSON
struct GraphEditorData {
    std::vector<NodeLayout> layouts;
    float viewOffsetX, viewOffsetY;
    float zoom;
};
```

### 7.2 编辑操作

```cpp
class GraphEditor {
    // 节点操作
    void moveNode(uint64_t nodeId, float x, float y);
    void resizeNode(uint64_t nodeId, float w, float h);

    // 选择
    void select(uint64_t nodeId);
    void selectMultiple(std::span<const uint64_t> nodeIds);
    void clearSelection();

    // 撤销/重做
    void undo();
    void redo();
};
```

---

## 8. 目录结构

```
AYGraph/
├── design.md
├── CMakeLists.txt
├── include/
│   └── AYGraph/
│       ├── AYGraph.h        # 主入口
│       ├── Graph.h          # Graph 主类
│       ├── Node.h           # Node 基类
│       ├── Pin.h            # Pin 定义
│       ├── Edge.h            # Edge 定义
│       ├── EvaluationContext.h # 求值上下文
│       ├── NodeRegistry.h    # 节点注册表
│       ├── MathNodes.h       # 数学节点
│       ├── VectorNodes.h     # 向量节点
│       └── Shader/
│           ├── ShaderGraph.h    # Shader 专用图
│           ├── ShaderNode.h      # Shader 节点
│           └── ShaderGenerator.h # 代码生成
│
└── src/
    ├── Graph.cpp
    ├── Node.cpp
    └── Shader/
        ├── ShaderGraph.cpp
        └── ShaderGenerator.cpp
```

---

## 9. 与 AYShader 的关系

### 9.1 继承关系

```
Graph (通用)
 │
 └─► ShaderGraph (Shader 专用)
       │
       ├─► ShaderNode (继承 Node)
       ├─► ShaderPin (继承 Pin)
       └─► ShaderEvaluator (扩展求值)
```

### 9.2 AYShader 使用 AYGraph

```cpp
// AYShader 内部使用
class ShaderCompiler {
    ShaderResult compile(const ShaderGraph& graph) {
        // 1. 拓扑排序
        auto order = graph.getExecutionOrder();

        // 2. 创建求值上下文
        ShaderEvaluationContext ctx(target);

        // 3. 执行每个节点，生成中间表示
        for (auto nodeId : order) {
            auto* node = graph.getNode(nodeId);
            node->evaluate(ctx);
        }

        // 4. 生成最终 Shader 代码
        return m_generator.generate(ctx);
    }
};
```

---

## 10. 实现优先级

### Phase 1: 核心
- [ ] Graph 主类（节点/连接管理）
- [ ] Node/Pin/Edge 基类
- [ ] 拓扑排序
- [ ] 求值引擎

### Phase 2: 内置节点
- [ ] InputNode/OutputNode/ConstantNode
- [ ] 数学节点（Add/Multiply/Clamp/Lerp）
- [ ] 向量节点（Split/Combine/Swizzle）

### Phase 3: Shader 专用
- [ ] ShaderGraph
- [ ] ShaderNode 类型
- [ ] 代码生成器

### Phase 4: 高级
- [ ] NodeRegistry（运行时节点注册）
- [ ] 序列化/反序列化
- [ ] 编辑器数据

---

## 11. 参考

- [UE Blueprint](https://docs.unrealengine.com/en-US/Engine/Blueprints/)
- [Unity Shader Graph](https://docs.unity3d.com/Packages/com.unity.shadergraph@6.9/manual/index.html)
- [Godot Visual Scripting](https://docs.godotengine.org/en/stable/tutorials/scripting/visual_scripting/index.html)
- [Node.js Dataflow](https://github.com/nodeflow/nodeflow)
- [UE Compute Graph](https://docs.unrealengine.com/en-US/Engine/Rendering/ComputeShader/)
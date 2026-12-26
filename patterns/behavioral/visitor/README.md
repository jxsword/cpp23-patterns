# Visitor（behavioral）

> 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作

## 意图与适用性

- **应用场景**：结构稳定、操作频繁新增；需要对异构元素做类型分派
- **不适用**：元素类型经常新增（classic 需改 Visitor 接口）；只有一种元素
- **示例领域**：AST 节点导出
- **GoF 参与者**：Visitor, ConcreteVisitor, Element, ObjectStructure

## 全部实现单元（7/7）

本模式目录提供 **classic 基线 + 6 类现代 C++23 变体**，共 7 个实现单元；其中 `modules` 为命名模块（由 `CPP23P_BUILD_MODULES` 门控编译），其余 6 个均为可独立编译的 header-only 单元，每个都提供 `run_demo()`。

| 变体 | 实现机制 | 矩阵标记 | 文件 |
|---|---|---|---|
| `classic` | 传统 OOP 基线（虚函数 / 继承 / 多态） | ○ 全量补齐（矩阵标 –，牵强但可行） | `variants/classic.hpp` |
| `concepts` | C++20 concepts 约束 + 编译期 static_assert | ★ 推荐 | `variants/concepts.hpp` |
| `crtp` | CRTP 静态多态（零虚函数开销） | ○ 全量补齐（矩阵标 –，牵强但可行） | `variants/crtp.hpp` |
| `ranges` | ranges / views 函数式管线 | ★ 推荐 | `variants/ranges.hpp` |
| `modules` | C++20/23 命名模块分区（特性门控） | ★ 推荐 | `variants/modules.cppm` |
| `coroutine` | coroutines / generator 惰性序列 | ★ 推荐 | `variants/coroutine.hpp` |
| `value_semantics` | 值语义 + variant / expected 错误通道 | ★ 推荐 | `variants/value_semantics.hpp` |

> 规划文档的「23 模式 × 6 变体覆盖矩阵」标 – 的组合，此处仍给出最小可行实现，保证「每种模式的所有实现」完整落地；取舍见 `docs/VARIANT_DECISION_GUIDE.md`。
>
> `variants/<variant>.hpp` 是规划约定路径的转发头，实现真身位于 `include/cpp23p/patterns/behavioral/visitor/variants/<variant>.hpp`（可安装、可被 `<...>` 包含）；`modules.cppm` 为模块接口真身。

## PlantUML 类图

```plantuml
@startuml visitor_class
' Visitor — GoF behavioral 模式经典结构
' 意图: 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作
skinparam classAttributeIconSize 0
title Visitor (behavioral) — classic 基线类图

class "Visitor" as C0 {
  +visitor_operation()
}
class "ConcreteVisitor" as C1 {
  +visitor_operation()
}
class "Element" as C2 {
  +visitor_operation()
}
class "ObjectStructure" as C3 {
  +visitor_operation()
}
C0 ..> C1 : collaborates
C1 ..> C2 : collaborates
C2 ..> C3 : collaborates

note right of C0
  现代变体: concepts / crtp / ranges
  modules / coroutine / value_semantics
end note
@enduml
```

（独立文件：`diagram.puml`）

## Mermaid 流程图

```mermaid
flowchart LR
%% Visitor — behavioral 模式流程与变体映射
    Client["Client / demo"] --> M["Visitor 机制"]
    R0["Visitor"]
    R1["ConcreteVisitor"]
    R2["Element"]
    R3["ObjectStructure"]
    M --> R0
    R0 --> R1
    R1 --> R2
    R2 --> R3
    M --> Impl["全部 7 实现单元"]
    M --> V0['classic']
    M --> V1['concepts']
    M --> V2['crtp']
    M --> V3['ranges']
    M --> V4['modules']
    M --> V5['coroutine']
    M --> V6['value_semantics']
    Impl --> Out["run_demo() 输出"]
```

（独立文件：`diagram.mmd`）

## 编译与运行

```bash
cmake --preset ci-debug && cmake --build --preset ci-debug --target cpp23p_demo_visitor
./build/debug/patterns/behavioral/visitor/cpp23p_demo_visitor
ctest --preset ci-debug -R visitor
```

## 取舍速查

- `classic`：运行时多态、易扩展新产品/状态，代价是虚调用与堆分配。
- `concepts` + `crtp`：编译期约束与静态多态，零虚调用，代价是模板实例化与错误信息长度。
- `ranges` / `coroutine`：声明式与惰性，适合流水线与遍历，代价是可读性门槛与生命周期注意事项。
- `value_semantics`：`variant` + `expected` 把分支与错误编码进类型，编译期穷尽检查，代价是 `visit` 样板。
- `modules`：更快的编译与显式导出面，代价是工具链门槛（CMake 3.28+ / Ninja / VS2026 生成器需 4.2+）。

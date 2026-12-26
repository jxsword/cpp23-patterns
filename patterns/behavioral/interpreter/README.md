# Interpreter（behavioral）

> 给定语言，定义文法表示与解释器来解释句子

## 意图与适用性

- **应用场景**：简单 DSL/表达式/规则；文法稳定且规模小
- **不适用**：文法复杂（该用解析器生成器）；性能敏感的大规模求值
- **示例领域**：算术表达式求值
- **GoF 参与者**：AbstractExpression, TerminalExpression, NonterminalExpression, Context

## 全部实现单元（7/7）

本模式目录提供 **classic 基线 + 6 类现代 C++23 变体**，共 7 个实现单元；其中 `modules` 为命名模块（由 `CPP23P_BUILD_MODULES` 门控编译），其余 6 个均为可独立编译的 header-only 单元，每个都提供 `run_demo()`。

| 变体 | 实现机制 | 矩阵标记 | 文件 |
|---|---|---|---|
| `classic` | 传统 OOP 基线（虚函数 / 继承 / 多态） | ○ 全量补齐（矩阵标 –，牵强但可行） | `variants/classic.hpp` |
| `concepts` | C++20 concepts 约束 + 编译期 static_assert | ★ 推荐 | `variants/concepts.hpp` |
| `crtp` | CRTP 静态多态（零虚函数开销） | ○ 全量补齐（矩阵标 –，牵强但可行） | `variants/crtp.hpp` |
| `ranges` | ranges / views 函数式管线 | ★ 推荐 | `variants/ranges.hpp` |
| `modules` | C++20/23 命名模块分区（特性门控） | ★ 推荐 | `variants/modules.cppm` |
| `coroutine` | coroutines / generator 惰性序列 | ○ 全量补齐（矩阵标 –，牵强但可行） | `variants/coroutine.hpp` |
| `value_semantics` | 值语义 + variant / expected 错误通道 | ★ 推荐 | `variants/value_semantics.hpp` |

> 规划文档的「23 模式 × 6 变体覆盖矩阵」标 – 的组合，此处仍给出最小可行实现，保证「每种模式的所有实现」完整落地；取舍见 `docs/VARIANT_DECISION_GUIDE.md`。
>
> `variants/<variant>.hpp` 是规划约定路径的转发头，实现真身位于 `include/cpp23p/patterns/behavioral/interpreter/variants/<variant>.hpp`（可安装、可被 `<...>` 包含）；`modules.cppm` 为模块接口真身。

## PlantUML 类图

```plantuml
@startuml interpreter_class
' Interpreter — GoF behavioral 模式经典结构
' 意图: 给定语言，定义文法表示与解释器来解释句子
skinparam classAttributeIconSize 0
title Interpreter (behavioral) — classic 基线类图

class "AbstractExpression" as C0 {
  +interpreter_operation()
}
class "TerminalExpression" as C1 {
  +interpreter_operation()
}
class "NonterminalExpression" as C2 {
  +interpreter_operation()
}
class "Context" as C3 {
  +interpreter_operation()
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
%% Interpreter — behavioral 模式流程与变体映射
    Client["Client / demo"] --> M["Interpreter 机制"]
    R0["AbstractExpression"]
    R1["TerminalExpression"]
    R2["NonterminalExpression"]
    R3["Context"]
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
cmake --preset ci-debug && cmake --build --preset ci-debug --target cpp23p_demo_interpreter
./build/debug/patterns/behavioral/interpreter/cpp23p_demo_interpreter
ctest --preset ci-debug -R interpreter
```

## 取舍速查

- `classic`：运行时多态、易扩展新产品/状态，代价是虚调用与堆分配。
- `concepts` + `crtp`：编译期约束与静态多态，零虚调用，代价是模板实例化与错误信息长度。
- `ranges` / `coroutine`：声明式与惰性，适合流水线与遍历，代价是可读性门槛与生命周期注意事项。
- `value_semantics`：`variant` + `expected` 把分支与错误编码进类型，编译期穷尽检查，代价是 `visit` 样板。
- `modules`：更快的编译与显式导出面，代价是工具链门槛（CMake 3.28+ / Ninja / VS2026 生成器需 4.2+）。

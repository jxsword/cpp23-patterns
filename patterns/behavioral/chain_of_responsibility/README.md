# Chain of Responsibility（behavioral）

> 使多个对象都有机会处理请求，避免请求发送者与接收者耦合

## 意图与适用性

- **应用场景**：多级审批/中间件/异常处理；处理者顺序可运行时编排
- **不适用**：只有一个处理者；必须保证有处理者且顺序固定
- **示例领域**：请求审批链
- **GoF 参与者**：Handler, ConcreteHandler, Client

## 全部实现单元（7/7）

本模式目录提供 **classic 基线 + 6 类现代 C++23 变体**，共 7 个实现单元；其中 `modules` 为命名模块（由 `CPP23P_BUILD_MODULES` 门控编译），其余 6 个均为可独立编译的 header-only 单元，每个都提供 `run_demo()`。

| 变体 | 实现机制 | 矩阵标记 | 文件 |
|---|---|---|---|
| `classic` | 传统 OOP 基线（虚函数 / 继承 / 多态） | ○ 全量补齐（矩阵标 –，牵强但可行） | `variants/classic.hpp` |
| `concepts` | C++20 concepts 约束 + 编译期 static_assert | ★ 推荐 | `variants/concepts.hpp` |
| `crtp` | CRTP 静态多态（零虚函数开销） | ★ 推荐 | `variants/crtp.hpp` |
| `ranges` | ranges / views 函数式管线 | ★ 推荐 | `variants/ranges.hpp` |
| `modules` | C++20/23 命名模块分区（特性门控） | ★ 推荐 | `variants/modules.cppm` |
| `coroutine` | coroutines / generator 惰性序列 | ★ 推荐 | `variants/coroutine.hpp` |
| `value_semantics` | 值语义 + variant / expected 错误通道 | ★ 推荐 | `variants/value_semantics.hpp` |

> 规划文档的「23 模式 × 6 变体覆盖矩阵」标 – 的组合，此处仍给出最小可行实现，保证「每种模式的所有实现」完整落地；取舍见 `docs/VARIANT_DECISION_GUIDE.md`。
>
> `variants/<variant>.hpp` 是规划约定路径的转发头，实现真身位于 `include/cpp23p/patterns/behavioral/chain_of_responsibility/variants/<variant>.hpp`（可安装、可被 `<...>` 包含）；`modules.cppm` 为模块接口真身。

## PlantUML 类图

```plantuml
@startuml chain_of_responsibility_class
' Chain of Responsibility — GoF behavioral 模式经典结构
' 意图: 使多个对象都有机会处理请求，避免请求发送者与接收者耦合
skinparam classAttributeIconSize 0
title Chain of Responsibility (behavioral) — classic 基线类图

class "Handler" as C0 {
  +chain_of_responsibility_operation()
}
class "ConcreteHandler" as C1 {
  +chain_of_responsibility_operation()
}
class "Client" as C2 {
  +chain_of_responsibility_operation()
}
C0 ..> C1 : collaborates
C1 ..> C2 : collaborates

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
%% Chain of Responsibility — behavioral 模式流程与变体映射
    Client["Client / demo"] --> M["Chain of Responsibility 机制"]
    R0["Handler"]
    R1["ConcreteHandler"]
    R2["Client"]
    M --> R0
    R0 --> R1
    R1 --> R2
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
cmake --preset ci-debug && cmake --build --preset ci-debug --target cpp23p_demo_chain_of_responsibility
./build/debug/patterns/behavioral/chain_of_responsibility/cpp23p_demo_chain_of_responsibility
ctest --preset ci-debug -R chain_of_responsibility
```

## 取舍速查

- `classic`：运行时多态、易扩展新产品/状态，代价是虚调用与堆分配。
- `concepts` + `crtp`：编译期约束与静态多态，零虚调用，代价是模板实例化与错误信息长度。
- `ranges` / `coroutine`：声明式与惰性，适合流水线与遍历，代价是可读性门槛与生命周期注意事项。
- `value_semantics`：`variant` + `expected` 把分支与错误编码进类型，编译期穷尽检查，代价是 `visit` 样板。
- `modules`：更快的编译与显式导出面，代价是工具链门槛（CMake 3.28+ / Ninja / VS2026 生成器需 4.2+）。

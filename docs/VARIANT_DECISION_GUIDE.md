# 变体取舍指南（7 个实现怎么选）

```mermaid
flowchart TD
    Q{"需要运行时替换实现?"}
    Q -- 是 --> CL["classic：虚函数 / 多态"]
    Q -- 否 --> Q2{"需要编译期约束?"}
    Q2 -- 是 --> CO["concepts + static_assert"]
    Q2 -- 否 --> Q3{"关注零开销分派?"}
    Q3 -- 是 --> CR["crtp 静态多态"]
    Q3 -- 否 --> Q4{"处理序列 / 流水线?"}
    Q4 -- 是 --> RA["ranges views"]
    Q4 -- 否 --> Q5{"惰性 / 异步?"}
    Q5 -- 是 --> COR["coroutine generator"]
    Q5 -- 否 --> Q6{"状态与错误进类型?"}
    Q6 -- 是 --> VS["variant + expected"]
    Q6 -- 否 --> MO["modules 显式导出面"]
```

| 变体 | 收益 | 代价 | 典型模式 |
|---|---|---|---|
| classic | 运行时扩展、直观 | 虚调用、堆分配、接口膨胀 | 全 23 模式基线 |
| concepts | 约束可读、编译期报错 | 模板错误信息长 | Factory Method、Visitor |
| crtp | 零虚调用、可内联 | 类型膨胀、CRTP 误用风险 | Template Method、Singleton |
| ranges | 声明式、组合性强 | 视图生命周期陷阱 | Iterator、Composite |
| modules | 编译加速、导出面显式 | 工具链门槛最高 | 全 23 模式（门控） |
| coroutine | 惰性/异步、少写状态机 | 协程句柄生命周期 | Iterator、Observer、Chain |
| value_semantics | 编译期穷尽、错误进类型 | `visit` 样板 | State、Interpreter、Visitor |

**关于「矩阵标 – 的组合」**：规划文档的覆盖矩阵标 – 仅表示"不推荐"，本仓库仍为这些组合提供最小可行实现，保证每种模式的全部 7 个实现落地；使用时应按上表优先选 ★ 推荐变体。

# ADR 0004 23 × 7 全量实现

- 状态：已接受
- 决策：每种模式提供 `classic / concepts / crtp / ranges / modules / coroutine / value_semantics` 共 7 个实现单元，合计 161 个；规划矩阵标 – 的组合也给出最小可行实现，README 中标注"○ 全量补齐"。
- 依据：用户要求"所有设计模式和每种模式的所有实现"，避免只交付推荐子集。
- 后果：`manifest.json` 记录 `recommended` 与 `build` 属性；`docs/IMPLEMENTATION_MATRIX.md` 作为全量清单；测试断言逐个覆盖 6 个可编译变体。

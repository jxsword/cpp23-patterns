# ADR 0005 mermaid + plantuml 双图描述

- 状态：已接受
- 决策：每模式 README 内嵌 PlantUML 类图与 Mermaid 流程图，并保留独立 `diagram.puml` / `diagram.mmd`；全局图放 `docs/diagrams/`。
- 依据：mermaid 适合渲染在 README/CI 页面，plantuml 适合精确表达 GoF 类关系与时序。
- 后果：生成器同时产出两类图；贡献指南要求新增文档同时给出两种描述。

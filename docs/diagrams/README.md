# 图目录（mermaid + plantuml）

| 文件 | 语言 | 内容 |
|---|---|---|
| `architecture.mmd` | Mermaid | 分层架构与依赖方向 |
| `architecture.puml` | PlantUML | 组件图（库 target 划分） |
| `layered.mmd` | Mermaid | 依赖单向向下 |
| `build_flow.mmd` | Mermaid | CMake 配置/模块扫描决策 |
| `ci_pipeline.mmd` | Mermaid | 5 条流水线 |
| `roadmap.mmd` | Mermaid | 阶段 0–6 路线（gantt） |
| `variant_matrix.mmd` | Mermaid | 23 模式 × 6 变体推荐矩阵 |
| `groups.puml` | PlantUML | 三组 23 模式分类 |
| `modules_deps.puml` | PlantUML | 命名模块依赖 |
| `sequence_dispatch.puml` | PlantUML | 模式调用时序（双分派示意） |
| `state_transitions.mmd` | Mermaid | 状态/策略/命令的流转示意 |

每模式目录内另有 `diagram.puml`（经典类图）与 `diagram.mmd`（机制 + 变体映射流程图），并内嵌进该模式 README。

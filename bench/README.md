# 基准（可选）

用于对照变体性能（如 `flat_map` vs `map`、静态多态 vs 虚调用）。默认不进 CI 关键路径；
启用时基于 `compile_commands.json` 与 Release 预设单独构建，结果写入 `docs/` 报告。

# cpp23-patterns

C++23 语境下 GoF 23 种设计模式的「活文档与参考实现库」：每个模式提供传统 OOP 基线与现代 C++23 变体，全部要求可编译、可运行、可单测、可对照。

## 当前状态

仓库处于 **规划阶段**，代码骨架尚未开工。完整规划见：

- [C++23 设计模式全覆盖项目规划](docs/Cpp23设计模式全覆盖项目规划.md)
- [关键特性三编译器最低门槛图](docs/figures/fig_feature_baseline.png)
- [23 模式 × 6 类变体覆盖矩阵](docs/figures/fig_pattern_variant_matrix.png)

## 技术基线

C++23 / CMake ≥ 3.28 / GCC 14+ / Clang 19+（libstdc++ 14）/ MSVC 19.39+（VS 17.9+），跨平台 Windows、Linux、macOS。

## 后续

按规划文档阶段 0–6 推进（脚手架 → compat/util → 三组模式 → modules 与文档 → 硬化发布），预计 10–14 周。

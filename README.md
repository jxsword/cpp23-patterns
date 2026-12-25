# cpp23-patterns

C++23 语境下 GoF 23 种设计模式的「活文档与参考实现库」：每个模式提供传统 OOP 基线与现代 C++23 变体，全部要求可编译、可运行、可单测、可对照。

## 当前状态

仓库处于 **规划阶段**，代码骨架尚未开工。完整规划见：

- [C++23 设计模式全覆盖项目规划](docs/Cpp23设计模式全覆盖项目规划.md)
- [关键特性三编译器最低门槛图](docs/figures/fig_feature_baseline.png)
- [23 模式 × 6 类变体覆盖矩阵](docs/figures/fig_pattern_variant_matrix.png)

## 技术基线

C++23 / CMake ≥ 3.28（Ninja + 模块扫描下限；`Visual Studio 18 2026` 生成器需 4.2+）/ GCC 14+ / Clang 19+（libstdc++ 14）/ MSVC 生成工具 14.52+（编译器 19.52、`_MSC_VER` 1952，随 VS 2026 18.12 / 18.11 LTSC 发布），跨平台 Windows、Linux、macOS。

> VS 2026 起 MSVC 生成工具版本（14.5x，v145 工具集）与 VS 版本（18.x）分离；14.52 才提供 `/std:c++23` 且宣布 STL「C++23 feature complete」。详见规划文档 1.3 节。

## 后续

按规划文档阶段 0–6 推进（脚手架 → compat/util → 三组模式 → modules 与文档 → 硬化发布），预计 10–14 周。

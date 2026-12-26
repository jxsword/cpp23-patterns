# ADR 0001 工具链基线

- 状态：已接受
- 决策：GCC 14+ / Clang 19+（libstdc++ 14）/ MSVC 生成工具 14.52+（19.52，`_MSC_VER` 1952），CMake ≥ 3.28（Ninja）。
- 依据：14.52 才提供 `/std:c++23` 并宣布 STL「C++23 feature complete」；`std::generator`、`std::flat_map`、`std::mdspan`、C++20 Modules 的可用门槛卡在这几处。VS 2026 起 MSVC 生成工具版本与 VS 版本分离，不再用旧映射推断。
- 后果：低于基线走 compat 垫片并标注"非基线、尽力而为"；`Visual Studio 18 2026` 生成器需 CMake 4.2+，主矩阵用 Ninja 规避。

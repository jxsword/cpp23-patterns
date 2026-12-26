# 全量验证报告

- 编译器：`x86_64-linux-gnu-g++-16 (Ubuntu 16.2.0-9ubuntu1) 16.2.0`（沙盒实际可用工具链）
- 编译开关：`-std=c++23 --sysroot=/data/workspace/toolchain/root -fno-use-linker-plugin -Wall -Wextra -Wpedantic -Werror -Wshadow -Wnon-virtual-dtor -Wold-style-cast -Wcast-align -Wunused -Woverloaded-virtual -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough -Wmisleading-indentation -Wduplicated-cond`（完整基线由 CI 的 GCC14 / Clang19 / MSVC14.52 覆盖）
- PCH 加速：开启（共用标准库/compat 头预编译，仅加速解析，不改变各实现的 #include 覆盖）
- 工具链注入方式：`CXX` / `STD` / `EXTRA_FLAGS` / `PATCH_EXE` 环境变量
- 合并 TU 语法检查：**24/24** 通过
  - 23 个「模式 TU」各包含该模式 6 个变体头 + 推荐入口，合计覆盖 **138 个变体实现头 + 23 个推荐入口**，并验证 7 个实现放在同一翻译单元不冲突
  - 1 个 core TU 覆盖 `compat/` 5 个垫片头 + `util/` 5 个工具头
- 可执行构建并运行：**46/46** 通过（23 demo + 23 test）
- demo 断言：每个 demo 输出 7 行（6 个可编译变体 + 推荐入口），共 161 行
- test 断言：每个 test 13 条 `CPP23P_CHECK`（6 变体 × 2 + 推荐入口），共 299 条
- 命名模块变体：23 个 `.cppm` 由 `CPP23P_BUILD_MODULES` 门控，本脚本只编译头文件路径；模块接口实测见 `docs/MODULE_VERIFICATION_REPORT.md`（25/25）
- 耗时：443.2s · 平台：Linux-6.6.69-cube.guest.3.3.1.2-gb0027f4cd117-x86_64-with-glibc2.35

> 该验证覆盖 **全部 138 个可编译实现单元 + 23 个推荐入口** 的编译与运行；
> 命名模块变体由 `tools/verify_modules.py` 单独验证，CMake/CTest 结果见 `docs/UBUNTU_GCC16_VALIDATION.md`。
> 跨编译器（Clang19 / MSVC14.52）与三平台矩阵仍以 CI 为准。

## 失败明细

- 语法检查失败：0 · 构建/运行失败：0

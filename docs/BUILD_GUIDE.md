# 构建指南

## 工具链矩阵

| 平台 | 编译器 | 备注 |
|---|---|---|
| Linux | GCC 14+ / Clang 19+（libstdc++ 14） | Clang 用 `--gcc-install-dir` 固定标准库 |
| Windows | MSVC 14.52（v145，`_MSC_VER` 1952） | VS 2026 18.12 / 18.11 LTSC |
| macOS | Apple Clang 16+，`-mmacosx-version-min=13.3` | macos-15 + Xcode 16 |

## 预设

| preset | 用途 |
|---|---|
| `ci-debug` | Debug + `-Werror` + 测试 |
| `ci-release` | Release + `-Werror` |
| `ci-modules` | 命名模块变体（需 Ninja + CMake 3.28+） |
| `ci-asan` | ASan（UBSan 可用 `CPP23P_SANITIZER=ubsan` 另配） |

```bash
cmake --preset ci-debug -DCMAKE_CXX_COMPILER=g++-14
cmake --build --preset ci-debug
ctest --preset ci-debug --output-on-failure
```

## CMake 关键决策（mermaid）

```mermaid
flowchart TD
    A["project(cpp23p CXX)"] --> B["CMAKE_CXX_STANDARD 23 / EXTENSIONS OFF"]
    B --> C["CMAKE_CXX_SCAN_FOR_MODULES=0 全局关闭"]
    C --> D{"CPP23P_BUILD_MODULES?"}
    D -- OFF --> E["INTERFACE 库 + demo + test"]
    D -- ON --> F["FILE_SET CXX_MODULES<br/>单 target 开启扫描"]
    E --> G["Warnings.cmake /W4 /WX 或 -Werror"]
    F --> G
    G --> H["FeatureProbe.cmake 探针生成 config"]
```

- `cmake_minimum_required(VERSION 3.28)`：C++20 命名模块脱离实验态的门槛。
- `Visual Studio 18 2026` 生成器在 **CMake 4.2** 才加入，默认 v145 工具集；主矩阵统一用 Ninja 规避。
- 探针用 `check_cxx_source_compiles` 实测，不信任 `__cpp_*` 特性宏（Clang 已实现 deducing this 却不定义宏）。
- 依赖：运行时零依赖；`CPP23P_USE_CATCH2=ON` 才用 FetchContent 拉 Catch2 v3；默认用 `cpp23p/test.hpp` mini 框架。

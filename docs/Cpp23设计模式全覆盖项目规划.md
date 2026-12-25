# C++23 设计模式全覆盖项目规划（GoF 23 模式现代实现）

## 摘要

本项目不是调研，而是一套可立即开工的工程蓝图：用一个 CMake + C++23 的跨平台的"模式实现库 + 可执行 demo"仓库，把 GoF 23 种模式逐一做成**可编译、可运行、可单测、可对照**的现代 C++23 实现。三条硬结论先行：(1) 工具链基线定在 **GCC 14+ / Clang 19+（配 libstdc++ 14） / MSVC 生成工具 14.52+（编译器 19.52、`_MSC_VER` 1952，随 VS 2026 18.12 Stable / 18.11 LTSC 发布）**——14.52 才提供 `/std:c++23` 并宣布 STL「C++23 feature complete」，是 MSVC 上 C++23 生产可用的分水岭；`std::generator`、`std::flat_map`、`std::mdspan`、C++20 Modules 在更低工具链上一律走 compat 垫片降级[1][16][18][23]。**从 VS 2026 起 MSVC 生成工具版本（14.5x，v145 平台工具集）与 VS 版本（18.x）解耦，二者不再一一对应**[16]。(2) 命名模块（Modules）在 CMake 3.28+ 才脱离实验态（Ninja + MSVC 14.34 工具集起），`Visual Studio 18 2026` 生成器则需 CMake 4.2+ 且默认 v145 工具集[4][5][20]；`import std` 至今无跨编译器一致实现，因此**模块封装作为"可选变体"而非主干**，主干仍用头文件 + 传统 include，模块版并行在 `modules/` 分区里做特性探测式构建[1][4]。(3) 23 模式 × 6 类变体（concepts / CRTP 静态多态 / ranges 函数式 / modules / coroutine / 值语义+expected）共约 90 个实现单元，用"每模式一目录 + 元数据 manifest"组织，CI 跑 3 平台 × 3–4 编译器 × 2 构建类型的矩阵，并以 sanitizer + 覆盖率 + clang-tidy 守住质量。路线图分阶段 0–6，约 10–14 周可交付完整骨架与全部 23 模式。

---

## 1. 整体架构概述

### 1.1 愿景与边界

**愿景**：做 C++23 语境下 GoF 23 模式的"活文档与参考实现库"——每个模式既有传统 OOP 写法作为对照基线，又给出尽够用的现代 C++23 变体，全部可编译运行、带单元测试与决策记录（ADR）。它面向的读者是：需要快速查"这个模式在 C++23 里该怎么写"的中高级 C++ 工程师、做代码评审与架构决策的人、以及教学场景。

**明确边界（不做什么）**：
- 不做成运行时框架或"模式容器"，不引入任何模式基类宏体系（避免"为模式而模式"的反模式）。
- 不追求把所有变体都做进生产依赖；变体是**示例与取舍说明**，库只暴露经过筛选的"推荐实现"。
- 不锁定 `import std` 为标准依赖；Modules 是实验变体，默认关闭。
- 不替代既有大型框架（如 DI 容器、信号槽库），仅展示机制与取舍。

### 1.2 分层架构

```
┌──────────────────────────────────────────────────────────┐
│  demos/            可执行示例（每模式 1 个 demo，可读输出）     │
├──────────────────────────────────────────────────────────┤
│  patterns/         23 模式实现（含传统基线 + 现代变体）        │
│    creational/ structural/ behavioral/                    │
├──────────────────────────────────────────────────────────┤
│  compat/           特性探测 + 降级垫片（flat_map/mdspan/…）   │
│  util/             concepts、类型工具、ID 生成、小工具         │
├──────────────────────────────────────────────────────────┤
│  modules/          C++20/23 命名模块分区（可选，特性门控）     │
└──────────────────────────────────────────────────────────┘
        ↑ 全部经 CMake target 依赖；测试独立于库二进制
```

分层原则：**依赖单向向下**，`demos` → `patterns` → `compat`/`util`，`modules` 与 `patterns` 平行（模块版实现同一接口，二选一编译）。

### 1.3 技术基线（版本门槛表）

下表给出**规划采用的最低可用版本**，来源为 cppreference 支持表、Kitware 官方说明、GCC/libstdc++ ChangeLog 与微软官方 MSVC 版本控制/发布文档[1][5][7][9][14][16][18][19][22]。带 ★ 者表示"该特性是本项目的关键路径，低于门槛必须降级"。

| 特性 | GCC | Clang | MSVC 生成工具（编译器版本号） | Apple Clang | 本项目策略 |
|---|---|---|---|---|---|
| C++23 语言核心（含 deducing this ★） | 14（14 才完整） | 18（部分 17） | 14.50+（19.50+；deducing this 自 19.32 起部分支持） | 15+（≈LLVM16+） | 基线 GCC14 / Clang19 / MSVC14.52 |
| std::expected ★ | 12 | 14 | 14.52（19.52；早期 19.30 起） | 13.1.6 | 可用，作为值语义错误通道 |
| std::generator ★ | 14（13 缺头） | 17–19 | 14.52（19.52，STL C++23 完备） | 15+ | 低于 14.52 用自写 coroutine generator 垫片 |
| ranges::to / zip / enumerate ★ | 13–16 | 15–19（部分） | 14.52（19.52） | 14+ | 探测后启用，缺则退化为手写循环 |
| std::flat_map / flat_set | 15（libstdc++15） | 17（部分） | 14.51 起新增，14.52 稳定 | 16+ | GCC/Clang 低于门槛仍须垫片；MSVC 14.52 原生 |
| std::mdspan ★ | 16 | 17（部分 18） | 14.51 起新增，14.52 稳定 | 16.0+ | 低于门槛用 `std::span`+手动索引或参考实现 |
| C++20 命名模块（p1689 扫描） | 14（2023-09 后） | 16+ | 14.34（v143 / VS2022 17.4）→ 14.52 大幅改进可靠性 | 17+（Xcode15+） | CMake≥3.28 + Ninja；VS2026 生成器需 CMake 4.2 |
| import std / std.compat | 15（实验） | 不全 | 14.52 起标准库模块可用，但跨编译器仍不一致 | 不全 | **不进入主干**，仅实验目标 |

**MSVC 版本口径（重要，易混淆）**[16][22]：
- **MSVC 生成工具版本**：14.50 / 14.51 / 14.52 —— 即用户常说的「14.5x」，对应 v145 平台工具集，每约六个月发一版。
- **编译器版本号**：19.50 / 19.51 / 19.52 —— cppreference 支持表与旧文档用的就是这套编号（VS2022 时代为 19.3x/19.4x）[6][24]。注意微软不同文档页对 VS2026 18.0 另有按 IDE 版本记 19.45 的表格，**本项目一律以「生成工具 14.5x」+ `_MSC_VER` 为准，不靠编译器版本号做判断**[22]。
- **`_MSC_VER`**：1950 / 1951 / 1952。
- **Visual Studio 版本**：18.0（2025-11，随 14.50）、18.12 Stable / 18.11 LTSC（2026-11-10，随 14.52）。**从 VS 2026 起 MSVC 版本控制与 VS 版本控制分离**，不能再用「VS 17.9 ↔ 19.39」的旧映射推断新版本[16]。
- cppreference 中「MSVC 19.32*/19.39/19.40+」属 VS2022 口径，仍是历史最低门槛参考；本规划把 MSVC 基线抬到 14.52，因 14.50/14.51 只能通过 `/std:c++latest` 或 `/std:c++23preview` 使用 C++23，14.52 才正式提供 `/std:c++23` 并宣布 STL「C++23 feature complete」[17][18][19]。

![关键特性门槛与 MSVC 14.5x 版本谱系](figures/fig_feature_baseline.png)
*图 1：上——GCC/Clang 关键 C++23 特性最低门槛（flat_map / mdspan / modules 是短板）；下——MSVC 生成工具 14.5x 版本谱系与 C++23 就绪度。数据来源：cppreference Compiler support、Kitware、GCC libstdc++ ChangeLog、Microsoft Learn 与 MSVC C++ Team Blog [1][5][7][9][16][17][18][19]*

> 说明：cppreference 表中大量条目标注 `*` 与"部分"，表示实现状态会随版本漂移。本项目**不把"部分支持"当作支持**，凡标"部分/实验"的一律走降级路径，并以编译期探针（`check_cxx_source_compiles`）而非特性测试宏作为唯一判据——因为已知 Clang 实现了 deducing this 却未定义 `__cpp_explicit_this_parameter`[1]。

### 1.4 阶段路线图（概览）

| 阶段 | 主题 | 周期 | 关键交付 |
|---|---|---|---|
| 0 | 基线脚手架 | 1 周 | CMake 骨架、presets、探针、CI 空跑 |
| 1 | 兼容层与工具 | 1 周 | compat（flat_map/mdspan 垫片）、util、concepts |
| 2 | 创建型 5 模式 | 2 周 | 5 模式 × 变体 + demo + 单测 |
| 3 | 结构型 7 模式 | 2–3 周 | 7 模式 × 变体 + demo + 单测 |
| 4 | 行为型 11 模式 | 3–4 周 | 11 模式 × 变体 + demo + 单测 |
| 5 | Modules 变体 + 文档 | 1–2 周 | modules 分区、Doxygen、ADR、索引 |
| 6 | 硬化与发布 | 1 周 | 覆盖率达标、sanitizer 清零、v1.0 标签 |

---

## 2. 项目目录结构（可直接落地）

```
cpp23-patterns/
├── CMakeLists.txt                 # 顶层：project()、标准、warn、sanitizer、模块扫描开关
├── CMakePresets.json              # 版本 10，configure/build/test 预设
├── CMakeUserPresets.json          # 本地覆盖（不入库）
├── vcpkg.json                     # 可选 manifest（fmt、Catch2 等）
├── .clang-format                  # 基于 Google/LLVM 风格定制
├── .clang-tidy                    # 规则集 + NOLINT 白名单
├── .gitignore
├── README.md
├── CONTRIBUTING.md
├── ADR/                           # 模式决策记录（架构决策）
│   ├── 0001-toolchain-baseline.md
│   ├── 0002-modules-optional.md
│   └── 0003-flatmap-fallback.md
├── cmake/
│   ├── FeatureProbe.cmake         # check_cxx_source_compiles 探针集合
│   ├── Warnings.cmake             #  compiler-specific warning flags + Werror
│   ├── Sanitizers.cmake           # asan/ubsan/tsan/lsan
│   ├── ModulesSupport.cmake       # FILE_SET CXX_MODULES、扫描策略
│   ├── Deps.cmake                 # FetchContent/CPM/vcpkg 三选一
│   └── PatternManifest.cmake      # 解析 manifest.json，自动生成 target 与索引
├── compat/                        # 降级垫片（库自用，不对外暴露为模式）
│   ├── include/cpp23p/compat/
│   │   ├── flat_map.hpp           # std::flat_map 或 sorted_vector_map
│   │   ├── mdspan.hpp             # std::mdspan 或最小实现
│   │   ├── generator.hpp          # std::generator 或自写 coroutine
│   │   └── print.hpp              # std::print 或 fmt::print 回退
│   └── CMakeLists.txt
├── util/
│   ├── include/cpp23p/util/{concepts.hpp,type_traits.hpp,uuid.hpp,assert.hpp}
│   └── CMakeLists.txt
├── modules/                       # C++20/23 命名模块（特性门控，默认 OFF）
│   ├── cpp23p.cppm                # export module cpp23p;
│   ├── patterns.cppm             # 分区聚合
│   └── CMakeLists.txt
├── patterns/
│   ├── creational/{singleton,factory_method,abstract_factory,builder,prototype}/
│   ├── structural/{adapter,bridge,composite,decorator,facade,flyweight,proxy}/
│   ├── behavioral/{chain_of_responsibility,command,interpreter,iterator,
│   │                mediator,memento,observer,state,strategy,template_method,visitor}/
│   └── CMakeLists.txt             # 遍历子目录，按 manifest 注册
├── demos/                         # 每模式一个可执行 demo（可读性优先）
│   └── <group>/<pattern>_demo.cpp
├── tests/                         # 每模式一个测试单元 + 编译期测试
│   ├── unit/<group>/<pattern>_test.cpp
│   ├── compile/                   # 编译期 static_assert 测试
│   └── CMakeLists.txt
├── bench/                         # 可选：变体性能对照（如 flat_map vs map）
├── docs/                          # Doxygen 输入、模式索引、图
│   └── patterns_index.md          # 由 manifest 生成
└── .github/workflows/{ci.yml, sanitizers.yml, coverage.yml, clang-tidy.yml}
```

**每个模式目录的标准化布局**（以 `factory_method` 为例）：

```
patterns/creational/factory_method/
├── manifest.json                  # 模式元数据（意图/变体/取舍/标签）
├── README.md                      # 从 manifest 渲染，含"何时用/何时不用"
├── include/cpp23p/patterns/creational/factory_method.hpp   # 推荐实现（库对外）
├── variants/
│   ├── classic.hpp                # 传统 OOP 基线（对照用）
│   ├── concepts.hpp               # concepts 约束版
│   ├── crtp.hpp                   # 静态多态/CRTP 版
│   ├── ranges.hpp                 # ranges/函数式版（适用时）
│   ├── modules.cppm               # modules 封装版（特性门控）
│   ├── coroutine.hpp              # 协程异步/惰性版（适用时）
│   └── value_semantics.hpp        # 值语义 + expected/variant 版
└── CMakeLists.txt                 # 注册 target + 变体为 INTERFACE/OBJECT 库
```

**命名规范**：
- 目录/文件名：`snake_case`；类型：`PascalCase`；概念：`CamelCase` 以 `Concept` 结尾或形容词（如 `Drawable`、`Cloneable`）；函数/变量：`snake_case`；宏：`UPPER_SNAKE`；命名空间 `cpp23p::patterns::<group>::<pattern>`，变体置于 `cpp23p::patterns::<group>::<pattern>::variants`。
- 变体文件名固定为 `classic/concepts/crtp/ranges/modules/coroutine/value_semantics`，便于脚本扫描生成索引。

**模式元数据（manifest.json）**——驱动索引生成、CI 与文档：

```json
{
  "id": "factory_method",
  "name": "Factory Method",
  "group": "creational",
  "intent": "定义创建对象的接口，让子类决定实例化哪一个类",
  "applicable_when": ["编译期已知产品族但运行时才定具体类型", "需要把 new 与业务解耦"],
  "not_applicable_when": ["产品只有一种且无扩展需求"],
  "variants": [
    {"kind": "classic",     "file": "variants/classic.hpp",     "verdict": "baseline"},
    {"kind": "concepts",    "file": "variants/concepts.hpp",    "verdict": "recommended"},
    {"kind": "crtp",        "file": "variants/crtp.hpp",        "verdict": "recommended"},
    {"kind": "value_semantics","file":"variants/value_semantics.hpp","verdict":"recommended"},
    {"kind": "modules",     "file": "variants/modules.cppm",    "verdict": "experimental"}
  ],
  "cpp23_features": ["concepts", "deducing-this", "std::expected"],
  "related": ["abstract_factory", "builder", "prototype"]
}
```

---

## 3. 模块划分与 CMake 配置要点

### 3.1 库 target 划分

采用**细粒度 INTERFACE/OBJECT 库 + 聚合 target**，避免"一个大 target 全量编译"导致 demo 与测试被迫链接全部模式。

| target | 类型 | 内容 | 依赖 |
|---|---|---|---|
| `cpp23p_util` | INTERFACE（头文件） | concepts、type_traits 工具 | — |
| `cpp23p_compat` | 静态/OBJECT | flat_map / mdspan / generator 垫片 | `cpp23p_util` |
| `cpp23p_patterns_creational` | OBJECT | 创建型 5 模式推荐实现 | util, compat |
| `cpp23p_patterns_structural` | OBJECT | 结构型 7 模式 | 同上 |
| `cpp23p_patterns_behavioral` | OBJECT | 行为型 11 模式 | 同上 |
| `cpp23p` | INTERFACE（聚合） | 统一入口，方便 demo/测试 | 上述全部 |
| `cpp23p_modules` | OBJECT（可选） | 命名模块分区 | 探测通过才构建 |
| `cpp23p_demo_<pattern>` | EXECUTABLE | 每模式一个 demo | `cpp23p` |
| `cpp23p_test_<pattern>` | EXECUTABLE | 每模式一个测试 | `cpp23p` + 测试框架 |

**为什么变体用 INTERFACE 而非各自编译**：多数变体是头文件（模板/concepts），不产生独立产物；只有 modules 变体与少数 coroutine 变体需要单独编译单元。

### 3.2 CMake 版本门槛与策略

- `cmake_minimum_required(VERSION 3.28)`：这是 C++20 命名模块脱离实验态的门槛（Ninja / VS2022+14.34 工具集 / Clang16+ / GCC14+）[1][4][5]。若团队暂不用模块，可降到 3.25。
- **VS 2026 生成器需 CMake ≥ 4.2**：`Visual Studio 18 2026` 生成器在 CMake 4.2 才加入，默认选 v145 平台工具集；`MSVC_TOOLSET_VERSION` 中 145 对应 VS 2026 (18.0)[20][21]。因此 3.28 只是"Ninja + 模块扫描"下限；CI 若走 VS2026 IDE 生成器，工具链镜像需自带 CMake 4.2+，或统一用 Ninja + MSVC 14.52 规避该门槛。
- `set(CMAKE_CXX_STANDARD 23)`、`set(CMAKE_CXX_STANDARD_REQUIRED ON)`、`set(CMAKE_CXX_EXTENSIONS OFF)`（关扩展可避开 Clang 16 模块的一个已知问题）[4]。
- **关键陷阱：禁用无谓的模块扫描**。CMake 3.28 起 CMP0155 默认 NEW，会对所有 C++20+ 源文件做模块扫描，拖慢构建并可能经 FetchContent 波及第三方。顶层在 `project()` 后立刻设置：
  ```cmake
  set(CMAKE_CXX_SCAN_FOR_MODULES 0 CACHE BOOL "" FORCE)  # 仅在需要模块的 target 上单独打开
  ```
  仅在 `cpp23p_modules` target 上通过 `set_target_properties(... PROPERTIES CXX_SCAN_FOR_MODULES ON)` 打开扫描[4][8]。
- 生成器：模块目标要求 Ninja 或 VS2022+/VS2026（后者需 CMake 4.2+）；非模块目标可用任意生成器。CI 默认 Ninja[4][20]。

### 3.3 可复制的 CMake 片段

**顶层 CMakeLists.txt（关键段）**：

```cmake
cmake_minimum_required(VERSION 3.28)   # Ninja+模块下限；VS 18 2026 生成器需 CMake 4.2+
project(cpp23p LANGUAGES CXX VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# MSVC 14.52 起由 CMake 映射为 /std:c++23；14.50/14.51 需 /std:c++23preview 或 /std:c++latest

# 避免 3.28+ 对全仓库做模块扫描（经 FetchContent 也会传染）
set(CMAKE_CXX_SCAN_FOR_MODULES 0)

option(CPP23P_BUILD_MODULES   "Build C++20 named modules variants" OFF)
option(CPP23P_BUILD_TESTS     "Build unit tests"                   ON)
option(CPP23P_BUILD_DEMOS     "Build runnable demos"              ON)
option(CPP23P_WERROR          "Treat warnings as errors"          ON)
option(CPP23P_SANITIZER       "asan|ubsan|tsan|lsan|none"          "none")
option(CPP23P_USE_VCPKG       "Use vcpkg manifest"                 OFF)
option(CPP23P_USE_CPM        "Use CPM.cmake for deps"            OFF)

include(cmake/Warnings.cmake)
include(cmake/Sanitizers.cmake)
include(cmake/FeatureProbe.cmake)
include(cmake/Deps.cmake)

add_subdirectory(compat)
add_subdirectory(util)
add_subdirectory(patterns)
if(CPP23P_BUILD_MODULES)
  include(cmake/ModulesSupport.cmake)
  add_subdirectory(modules)
endif()
if(CPP23P_BUILD_TESTS) enable_testing(); add_subdirectory(tests) endif()
if(CPP23P_BUILD_DEMOS) add_subdirectory(demos) endif()
```

**特性探针（cmake/FeatureProbe.cmake）**——不信任特性测试宏，一律编译探针：

```cmake
include(CheckCXXSourceCompiles)
set(_save ${CMAKE_REQUIRED_FLAGS})
if(MSVC)
  # 14.52+ 支持 /std:c++23；14.50/14.51 改 /std:c++23preview
  set(CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS} /std:c++23")
else()
  set(CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS} -std=c++23")
endif()

check_cxx_source_compiles("
  #include <generator>
  std::generator<int> f(){ co_yield 1; }
  int main(){}" CPP23P_HAS_GENERATOR)

check_cxx_source_compiles("
  #include <flat_map>
  int main(){ std::flat_map<int,int> m; }" CPP23P_HAS_FLAT_MAP)

check_cxx_source_compiles("
  #include <mdspan>
  int main(){ int a[4]{}; std::mdspan<int,std::extents<size_t,2,2>> s(a); }" CPP23P_HAS_MDSPAN)

check_cxx_source_compiles("
  struct S{ template<class Self> void f(this Self&&){} };
  int main(){ S s; s.f(); }" CPP23P_HAS_DEDUCING_THIS)

set(CMAKE_REQUIRED_FLAGS ${_save})

# 生成 compat 配置头
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/config.hpp.in
               ${CMAKE_CURRENT_BINARY_DIR}/include/cpp23p/config.hpp @ONLY)
```

**Warning-as-error（cmake/Warnings.cmake）**：

```cmake
function(cpp23p_set_warnings tgt)
  if(MSVC)
    target_compile_options(${tgt} PRIVATE /W4 /permissive- /w44265 /w44287)
    if(CPP23P_WERROR) target_compile_options(${tgt} PRIVATE /WX) endif()
  else()
    target_compile_options(${tgt} PRIVATE
      -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor -Wold-style-cast
      -Wcast-align -Wunused -Woverloaded-virtual -Wnull-dereference
      -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough)
    if(CPP23P_WERROR) target_compile_options(${tgt} PRIVATE -Werror) endif()
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
      target_compile_options(${tgt} PRIVATE -Wmisleading-indentation -Wduplicated-cond)
    endif()
  endif()
endfunction()
```

**模块支持（cmake/ModulesSupport.cmake）**——仅在探测通过且生成器合适时启用：

```cmake
# CMake 3.28+ 官方模块支持：Ninja / VS2022+（VS 18 2026 生成器需 CMake 4.2+）/ Clang16+ / GCC14+
if(NOT (CMAKE_GENERATOR MATCHES "Ninja|Visual Studio"))
  message(WARNING "Modules need Ninja or VS2022+/VS2026; skipping cpp23p_modules")
  return()
endif()
add_library(cpp23p_modules OBJECT)
target_sources(cpp23p_modules PUBLIC
  FILE_SET CXX_MODULES FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/modules/cpp23p.cppm
    ${CMAKE_CURRENT_SOURCE_DIR}/modules/patterns.cppm)
set_target_properties(cpp23p_modules PROPERTIES CXX_SCAN_FOR_MODULES ON)
target_compile_features(cpp23p_modules PUBLIC cxx_std_23)
```

> 注意：内部模块分区（`module M:part;`）在 CMake 与 MSVC 之外编译器上语义不一致，**实现单元一律只写 `module M;`**，即使定义的是分区内声明的实体，也不要写 `module M:part;`[4]。

### 3.4 跨平台 / 跨编译器差异处理

- **Windows/MSVC**：VS 2026 起版本口径改为「生成工具 14.5x（v145）↔ 编译器 19.5x ↔ `_MSC_VER` 195x」，且与 VS 18.x 版本分离[16][17][22]。14.50/14.51 只能用 `/std:c++latest` 或 `/std:c++23preview`；**14.52 才正式提供 `/std:c++23` 并宣布 STL「C++23 feature complete」，也是 LTS 工具集（VS 2026 18.12 Stable / 18.11 LTSC，2026-11-10）**[18][19]。规划用 CMake 的 `cxx_std_23` 由 CMake 自行翻译；CI 固定 MSVC 14.52，低于此的组合走 compat 垫片并标注为「非基线、尽力而为」。`/W4` 而非 `/Wall`（后者噪声过大）。
- **Linux/GCC+Clang**：默认 libstdc++；Clang 在 Linux 上会挑最高版本 GCC 的 libstdc++，已知 Clang 18 + GCC14 的 libstdc++ 存在 `std::expected` 头被 concepts 版本门挡住的问题，CI 固定 Clang 19 + GCC 14 组合，或在 Clang 任务用 `--gcc-install-dir=` 指明[1]。
- **macOS/Apple Clang**：版本号与上游 LLVM 不对齐（Apple Clang 15 ≈ LLVM 16）。`std::format`/`std::print` 需 `-mmacosx-version-min=13.3`，否则链接期或运行期崩溃；CI 用 macos-15 + Xcode16，并统一设置部署目标[1]。
- **路径/文件系统**：只用 `std::filesystem`，不假设大小写敏感；demo 输出目录用 `std::filesystem::temp_directory_path()`。
- **行尾与编码**：`.gitattributes` 强制 `*.cpp text eol=lf`；源码 UTF-8 无 BOM。

### 3.5 依赖管理策略

优先级：**零运行时依赖**是本项目的卖点，仅测试与可选工具用第三方。

- 默认：`FetchContent_Declare` + `FetchContent_MakeAvailable` 拉取 Catch2 v3（测试）与 fmt（compat 回退打印）。
- 可选：`CPM.cmake`（`cmake/CPM.cmake` 单文件）简化版本锁定与缓存。
- 企业场景：`vcpkg.json` manifest + `vcpkg` toolchain，CI 用 `vcpkg` 缓存。
- 三者互斥由 `CPP23P_USE_CPM` / `CPP23P_USE_VCPKG` 切换，默认 FetchContent。

```cmake
# cmake/Deps.cmake（节选）
include(FetchContent)
FetchContent_Declare(Catch2 GIT_REPOSITORY https://github.com/catchorg/Catch2.git
                            GIT_TAG v3.7.1)
FetchContent_MakeAvailable(Catch2)
# 仅当探针失败时才拉 fmt 作 std::print 回退
if(NOT CPP23P_HAS_PRINT)
  FetchContent_Declare(fmt GIT_REPOSITORY https://github.com/fmtlib/fmt.git GIT_TAG 11.1.4)
  FetchContent_MakeAvailable(fmt)
endif()
```

---

## 4. 创建型模式（5 种）实现规划

**共同取舍基调**：创建型模式在 C++23 里最大的变化是——**工厂不必再返回裸指针/基类指针**，`std::unique_ptr` + `std::expected` 让"创建可能失败"成为类型的一部分；`std::move_only_function` 让延迟构造更便宜；deducing this 让 Builder 的链式 API 一处定义同时适配 `&`/`const&`/`&&`。

| 模式 | 意图与适用 | 现代 C++23 实现要点（变体） | 取舍与选择建议 |
|---|---|---|---|
| **Singleton** | 全局唯一访问点；配置、日志、设备句柄 | ①Meyers 单例（`static T` 局部静态，线程安全）②concepts 约束 `TSingleton`③CRTP `Singleton<T>` 基类（统一生命周期）④modules 封装隐藏实例⑤值语义：`expected<T&,ErrorCode>` 的惰性初始化 | 默认 Meyers；CRTP 仅用于多个单例需统一管控；**禁止**双检锁裸写；测试需 `reset_for_testing()` 钩子 |
| **Factory Method** | 子类决定实例化哪个类；框架扩展点 | ①classic 虚工厂②concepts 约束 `Product`③CRTP 静态工厂（无虚表）④`std::move_only_function` 可调用工厂⑤值语义 `expected<unique_ptr<P>,Err>`⑥ranges：按谓词选构造 | 优先 concepts+CRTP（零虚表）；需运行时可插拔再用 `move_only_function` 注册表 |
| **Abstract Factory** | 创建相关对象族而不指定具体类 | ①classic 抽象工厂接口②concepts 约束"家族"③变体+`std::variant` 返回④modules 封装产品族⑤值语义工厂返回 `expected` | 产品族稳定且编译期可知时用 concepts+variant（无堆分配）；需运行期换肤/换平台时保留虚接口 |
| **Builder** | 分步构造复杂对象；避免 telescoping ctor | ①classic 链式 Builder②**deducing this** 一份 `build()` 适配左值/右值/const③CRTP Builder 复用步骤④concepts 约束步骤完备性（编译期校验必填字段）⑤ranges：从 range 收集后构建 | deducing this 是 C++23 最大增益点，消除 3 份重载；concepts 可做"必填字段"编译期检查，替代运行时校验 |
| **Prototype** | 以原型克隆出新对象；避免子类爆炸 | ①classic `clone()` 虚②concepts `Cloneable`③CRTP `Cloneable<T>` 自动 `clone()`④值语义：拷贝/移动即原型（多数场景可退化为值语义） | C++ 里值语义往往比 Prototype 更自然；仅当多态克隆必需时用 CRTP 消除样板 |

**Builder 的 deducing this 示例（规划采纳的推荐实现）**：

```cpp
// patterns/creational/builder/variants/deducing_this.hpp
class HttpRequest {
  std::string url_, body_; int timeout_{30};
public:
  template<class Self>
  auto&& url(this Self&& self, std::string u) {
    self.url_ = std::move(u); return std::forward<Self>(self);
  }
  template<class Self>
  auto&& timeout(this Self&& self, int t) {
    self.timeout_ = t; return std::forward<Self>(self);
  }
  // 单份定义即可用于 HttpRequest{}.url(...) 与 const/&& 场景
};
```

**选择建议总表（创建型）**：编译期产品族 → concepts/CRTP；运行期可插拔 → `move_only_function` 注册表；可能失败的创建 → 返回 `std::expected`；单例 → Meyers（不要"聪明"）。

---

## 5. 结构型模式（7 种）实现规划

**共同取舍基调**：结构型模式在 C++23 的主线是"**用值与概念替代继承层次**"。Adapter 可用概念 + 派生适配替代多重继承；Bridge 用 `unique_ptr<Impl>` + Pimpl；Decorator 用 `std::move_only_function` 或范围适配器替代层层继承；Proxy 可用 `lazy` + coroutine 实现惰性/异步代理。

| 模式 | 意图与适用 | 现代 C++23 实现要点 | 取舍与选择建议 |
|---|---|---|---|
| **Adapter** | 接口转换，让不兼容接口协同 | ①classic 类适配器（多继承）/对象适配器（组合）②concepts 约束"可适配"③ranges 视图适配（`views::transform` 做惰性适配）④modules 封装适配层⑤值语义适配器（包装值而非指针） | 优先对象组合 + concepts；ranges 场景直接写视图，别写适配器类 |
| **Bridge** | 抽象与实现分离，各自扩展 | ①classic 抽象+实现层次②Pimpl（`unique_ptr<Impl>`）③concepts 约束实现契约④CRTP 静态桥（编译期选定实现）⑤modules 隐藏实现细节 | Pimpl 是 C++ 最常用的 Bridge；需编译期多态用 CRTP；跨模块边界用 Pimpl 稳 ABI |
| **Composite** | 部分-整体树形结构，统一处理 | ①classic 组件基类+叶子/组合②concepts `CompositeNode`③**ranges 惰性遍历** + `std::generator` 深度优先④值语义：`vector<unique_ptr<Node>>` 或 `variant<Leaf,Node>`⑤modules 封装 | 遍历逻辑用 `std::generator` 协程写最清晰；值语义 `variant` 可免虚表但牺牲开放扩展 |
| **Decorator** | 动态附加职责 | ①classic 装饰基类链②`std::move_only_function` 装饰（无继承）③ranges 适配器装饰（函数式组合）④CRTP 静态装饰⑤modules 封装 | 装饰层次多时用 `move_only_function` 或范围适配器，避免"装饰者类爆炸"；仅有 1–2 个装饰时直接写包装类 |
| **Facade** | 为子系统提供统一简化的接口 | ①classic 门面类②concepts 约束子系统能力③**coroutine 异步门面**（`task<T>` 风格）④modules 门面（隐藏全部子系统）⑤值语义门面返回 `expected` | 门面应是"薄"的；用 modules 把子系统彻底隐藏是现代最强增益；异步入口用协程 |
| **Flyweight** | 共享细粒度对象省内存 | ①classic 工厂+共享池②`std::flat_map` 作为键→实例表（缓存友好）③concepts 约束"可共享"④modules 封装工厂⑤值语义：内部存储+外部状态分离 | `flat_map` 是小键集热查找的理想结构（优于 `map`）；注意 `flat_map` 门槛（GCC15）需垫片 |
| **Proxy** | 占位控制访问（惰性/远程/保护） | ①classic 虚代理②**coroutine 异步代理**（`co_await` 取真实值）③惰性代理（`optional<T>` 延迟求值）④CRTP 静态代理⑤modules 隐藏真实主题⑥值语义：写时复制代理 | 惰性/远程场景优先协程代理；保护代理用 concepts 约束权限；避免"智能指针即代理"的误解 |

**Composite 的 ranges + generator 遍历（推荐实现）**：

```cpp
// patterns/structural/composite/variants/generator_traversal.hpp
struct Node { std::vector<std::unique_ptr<Node>> children; int value{}; };

std::generator<int> dfs(const Node& n) {
  co_yield n.value;
  for (const auto& c : n.children)
    for (int v : dfs(*c)) co_yield v;   // 协程栈即遍历栈，无需手写迭代器
}
// 消费：auto v = dfs(root) | std::views::filter(...) | std::ranges::to<std::vector>();
```

> 注意：`std::generator` 建模 **input_range（单趟）**，不可重复遍历；demo 中需重复遍历时应物化到容器[1]。

**选择建议总表（结构型）**：树遍历 → generator；装饰/适配 → 优先函数对象与范围适配器；跨 ABI 边界 → Pimpl/Bridge；共享小对象表 → flat_map + 垫片；惰性/远程 → 协程代理。

---

## 6. 行为型模式（11 种）实现规划

**共同取舍基调**：行为型模式是 C++23 增益最大的一组。`std::variant` + `std::visit` 让 Visitor/State/Chain 无需 intrusive 双分派；`std::expected` 让命令/责任链的错误通道类型化；coroutine 让迭代器、观察者（异步流）、状态机天然惰性/异步；deducing this 让递归访问与链式命令更简洁。

| 模式 | 意图与适用 | 现代 C++23 实现要点 | 取舍与选择建议 |
|---|---|---|---|
| **Chain of Responsibility** | 请求沿链传递直到被处理 | ①classic 处理器基类②`std::move_only_function` 链③ranges：处理器范围 + `views::filter`④**coroutine 异步链**（`co_await` 下一处理器）⑤值语义 `expected` 短路返回 | 无状态处理用 `move_only_function` 列表最轻；异步/IO 链用协程 |
| **Command** | 请求封装为对象，支持撤销/排队 | ①classic 命令接口②`std::move_only_function<void()>` 命令③**值语义 undo 栈**（`vector<command>`）④coroutine 异步命令⑤concepts 约束 `Command`⑥modules 封装 | 多数场景 `move_only_function` + 栈即可，无需命令类层次；需撤销用双栈 |
| **Interpreter** | 文法表示与解释 | ①classic 表达式类层次②**变体 + visit**（AST = `variant<...>`，解释 = visit）③`std::generator` 惰性产生解析结果④ranges 词法分析管线⑤modules 封装文法 | AST 用 `variant` 表达最干净；解释用 `visit` 而非虚的 `interpret()`；复杂文法交解析器生成器 |
| **Iterator** | 顺序访问聚合而不暴露内部 | ①classic 迭代器对②**`std::generator` 协程迭代器**（最简）③ranges 自定义视图（`view_interface` + `ranges::range`）④concepts 约束迭代器类别⑤modules 封装 | 自定义遍历**首选 `std::generator`**；需多趟/双向再写正式迭代器；ranges 适配器优先于手写迭代器类 |
| **Mediator** | 集中对象间交互，降低耦合 | ①classic 中介基类②`std::move_only_function` 回调表③**coroutine 异步中介**（事件总线）④concepts 约束 `Colleague`⑤modules 封装 | 简单场景用回调表；复杂交互用协程事件循环；避免"上帝中介" |
| **Memento** | 捕获外部化对象状态以便恢复 | ①classic 备忘录+保管人②**值语义快照**（直接拷贝状态对象）③`flat_map<string,variant>` 版本化状态④modules 隐藏实现细节 | C++ 值语义常使 Memento 退化为"存个副本"；仅当状态需外部化序列化时才需要正式备忘录 |
| **Observer** | 一对多依赖，状态变更通知 | ①classic 主题/观察者②`std::move_only_function` 回调列表③**协程异步观察者**（`generator` 推送流/`awaitable` 事件）④ranges 拉模型（`views` 而非 push）⑤concepts 约束可观察⑥modules 封装 | push 模型用 `move_only_function` 列表；需背压/异步用协程流；考虑"拉模型"（range）替代 push |
| **State** | 状态驱动行为，运行时切换 | ①classic 状态基类+上下文②**`variant<States>` + visit**（状态即变体，无虚表）③concepts 约束状态契约④coroutine 状态机（`co_await` 转移）⑤CRTP 静态状态⑥值语义 `expected` 转移结果 | 状态集封闭 → variant+visit（编译期穷尽检查）；开放扩展 → 虚基类；异步协议 → 协程状态机 |
| **Strategy** | 封装算法族，可互换 | ①classic 策略接口②**`std::move_only_function` 策略**（免接口）③concepts 约束策略④CRTP 静态策略（编译期择优）⑤ranges 算法策略⑥modules 封装⑦值语义：策略返回 `expected` | 默认 `move_only_function`；性能敏感且编译期可定 → concepts/CRTP；需运行时配置 → 函数对象 |
| **Template Method** | 骨架固定，步骤延迟到子类 | ①classic 虚步骤②**CRTP 静态模板方法**（编译期多态，无虚表）③concepts 约束步骤④deducing this 消除 const/非 const 重载⑤`if consteval` 编译期/运行期分派 | 性能敏感 → CRTP；需运行期扩展 → 虚函数；C++23 的 deducing this 让 CRTP 写法大幅简化 |
| **Visitor** | 对元素结构施加新操作而不改元素 | ①classic 双分派 `accept/visit`②**`std::variant` + `std::visit`**（无 intrusive，推荐）③`std::generator` 惰性访问④ranges 遍历 + 访问⑤concepts 约束可访问⑥modules 封装 | 元素类型封闭 → variant+visit（强类型穷尽）；开放扩展 → classic accept/visit；避免"伪访问者" |

**State 的 variant+visit 推荐实现**：

```cpp
// patterns/behavioral/state/variants/variant_state.hpp
struct Idle { int ticks{}; };
struct Running { int progress{}; };
struct Done { int result{}; };
using State = std::variant<Idle, Running, Done>;

struct Context {
  State st{Idle{}};
  void tick() {
    std::visit(*this, st);            // 编译期穷尽检查，新增状态必编译失败
  }
  void operator()(Idle& s)    { st = Running{s.ticks + 1}; }
  void operator()(Running& s){ if (++s.progress >= 100) st = Done{s.progress}; }
  void operator()(Done&)      { /* 终态 */ }
};
```

**Observer 的协程流（异步变体）**：

```cpp
// patterns/behavioral/observer/variants/coroutine_stream.hpp
template<class T> struct EventStream {
  std::generator<T> events;          // 拉取式异步流，消费者用 ranges 组合
};
// 生产端 co_yield 事件；消费端 for (auto e : stream.events | views::take(N)) ...
```

**选择建议总表（行为型）**：算法可调用 → `move_only_function`；封闭类型集分派 → `variant+visit`（State/Visitor/Interpreter）；遍历 → generator；性能敏感编译期多态 → CRTP/concepts；异步/背压 → coroutine；失败通道 → `std::expected`。

![23模式×6类变体覆盖矩阵](figures/fig_pattern_variant_matrix.png)
*图 2：23 模式 × 6 类现代 C++23 实现变体推荐覆盖矩阵（●=提供该变体，–=不适用）。数据来源：本规划的模式—变体映射设计。*

---

## 7. 测试、覆盖率与 CI 策略

### 7.1 测试框架选型

**主选 Catch2 v3**：单头文件/轻依赖、BDD 风格可读性好、编译友好、支持 `REQUIRE_THROWS`/匹配器，适合"示例即文档"的项目。GoogleTest 作为**可选**（其 gmock 在需要 mock 外部依赖时有用，但本项目模式实现多为头文件模板，mock 需求低）。doctest 备选（编译最快，但表达式分解能力弱于 Catch2）。

**测试分层**：
- `tests/unit/`：每模式一个 `_test.cpp`，验证行为契约（创建型验证生命周期；结构型验证组合/委派；行为型验证分派与状态转移）。
- `tests/compile/`：编译期测试，`static_assert` 验证 concepts 约束确实拒绝非法用法（"负向编译测试"用 `check_cxx_source_compiles` 在 CMake 层做）。
- `demos/`：每个 demo 既是示例也是**冒烟测试**（CI 跑一遍不崩溃即过）。
- `bench/`：可选微基准，对比 `flat_map` vs `map`、虚分派 vs variant visit。

```cmake
# tests/CMakeLists.txt（节选）
FetchContent_MakeAvailable(Catch2)
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
foreach(p ${CPP23P_PATTERNS})
  add_executable(cpp23p_test_${p} unit/${p}_test.cpp)
  target_link_libraries(cpp23p_test_${p} PRIVATE cpp23p Catch2::Catch2WithMain)
  cpp23p_set_warnings(cpp23p_test_${p})
  catch_discover_tests(cpp23p_test_${p})
endforeach()
```

### 7.2 CI 矩阵（GitHub Actions）

**构建矩阵**：3 平台 × 多编译器 × 2 构建类型。要点：
- Linux：GCC 14 + Clang 19（固定组合避开 Clang+libstdc++ 版本错配）[1]。
- Windows：MSVC 生成工具 **14.52**（编译器 19.52 / `_MSC_VER` 1952，VS 2026 18.12）+ 可选 MinGW；runner 镜像需预装 VS 2026 与 MSVC 14.52 组件，否则在 workflow 里用 Visual Studio Installer 显式安装。低版本 MSVC 仅作 compat 降级验证任务，不进主矩阵。
- macOS：macos-15 + Xcode16（Apple Clang 16，支持 deducing this），设 `-mmacosx-version-min=13.3`。
- 构建类型：Debug + Release（Release 开 LTO 可选）。

```yaml
# .github/workflows/ci.yml（要点）
name: ci
on: [push, pull_request]
jobs:
  build:
    strategy:
      fail-fast: false
      matrix:
        include:
          - {os: ubuntu-24.04, cc: gcc-14,   cxx: g++-14,        gen: Ninja}
          - {os: ubuntu-24.04, cc: clang-19, cxx: clang++-19,     gen: Ninja}
          - {os: windows-latest, cc: cl,     cxx: cl,            gen: Ninja}   # VS 2026 / MSVC 14.52；Ninja 规避 VS18 生成器需 CMake 4.2+
          - {os: macos-15,     cc: clang,   cxx: clang++,        gen: Ninja}
        build_type: [Debug, Release]
    runs-on: ${{ matrix.os }}
    steps:
      - uses: actions/checkout@v4
      - name: Install deps (Linux)
        if: runner.os == 'Linux'
        run: sudo apt-get update && sudo apt-get install -y ninja-build g++-14 clang-19
      - name: Configure
        run: >
          cmake --preset ci-${{ matrix.build_type }}
          -DCMAKE_C_COMPILER=${{ matrix.cc }}
          -DCMAKE_CXX_COMPILER=${{ matrix.cxx }}
      - name: Build
        run: cmake --build --preset ci-${{ matrix.build_type }}
      - name: Test
        run: ctest --preset ci-${{ matrix.build_type }} --output-on-failure
```

> Windows 条目选 Ninja 而非 `Visual Studio 18 2026` 生成器，是为了让 CMake 3.28+ 即可跑主矩阵；若改用 VS18 生成器，镜像需自带 CMake 4.2+ 并显式选 `v145` 工具集[20]。CI 中用 `_MSC_VER` / `MSVC_TOOLSET_VERSION` 断言为 1952 / 145，避免误装旧工具集[21]。

**独立任务**：
- `sanitizers.yml`：asan+ubsan（Linux GCC/Clang）、tsan（单独任务，因与 asan 互斥）、lsan。用 `CPP23P_SANITIZER` 选项驱动。
- `coverage.yml`：GCC + `--coverage`，lcov/gcovr 生成报告，上传 Codecov；阈值建议行覆盖 ≥ 85%。
- `clang-tidy.yml`：增量扫描 PR；`clang-format` 用 `clang-format-diff` 检查格式。
- `modules.yml`（可选）：单独任务验证 `CPP23P_BUILD_MODULES=ON` 在 Ninja + GCC14 / Clang19 / MSVC 14.52 下可构建；14.52 对 C++ modules 的诊断、依赖场景与链接期反馈有明显改进，是模块变体的首选验证平台[18]。

**CMakePresets.json（版本 10）要点**：

```json
{
  "version": 10,
  "cmakeMinimumRequired": {"major": 3, "minor": 28, "patch": 0},
  "configurePresets": [
    {"name": "ci-debug",   "binaryDir": "${sourceDir}/build/debug",
     "cacheVariables": {"CMAKE_BUILD_TYPE": "Debug",
                        "CPP23P_WERROR": "ON", "CPP23P_BUILD_TESTS": "ON"}},
    {"name": "ci-release", "binaryDir": "${sourceDir}/build/release",
     "cacheVariables": {"CMAKE_BUILD_TYPE": "Release", "CPP23P_WERROR": "ON"}},
    {"name": "ci-modules", "binaryDir": "${sourceDir}/build/modules",
     "cacheVariables": {"CPP23P_BUILD_MODULES": "ON", "CMAKE_CXX_SCAN_FOR_MODULES": "ON"}}
  ],
  "buildPresets":  [{"name": "ci-debug",   "configurePreset": "ci-debug"},
                    {"name": "ci-release", "configurePreset": "ci-release"}],
  "testPresets":   [{"name": "ci-debug",   "configurePreset": "ci-debug",
                     "output": {"outputOnFailure": true}}]
}
```

> CMakePresets 版本 8+ 支持 `$schema` 与 `$comment`，版本 10 允许注释，便于把"为什么这么配"写进预设文件本身[2]。

---

## 8. 编码规范与文档要求

### 8.1 编码规范（.clang-format / .clang-tidy）

- **风格**：基于 Google C++ Style，缩进 2 空格、列宽 100、指针对齐左、`#include` 分类排序（相关头文件优先）。
- **命名**：见 §2。禁止匈牙利命名；禁止 `using namespace` 于头文件。
- **现代 C++ 守则**：RAII 优先；裸 `new/delete` 仅在 demo 标注"反例"时出现；所有权用 `unique_ptr`/`shared_ptr` 明示；接口用 `std::span`/`string_view`/`mdspan` 传视图；错误用 `std::expected` 而非异常跨模块边界；`constexpr`/`consteval` 尽量用。
- **clang-tidy 启用集**：`bugprone-*`、`performance-*`、`modernize-*`、`cppcoreguidelines-*`、`readability-*`、`concurrency-*`，关闭误报高的 `cppcoreguidelines-pro-type-*` 部分项；`Werror` + `clang-tidy` 在 CI 增量跑。

### 8.2 文档要求

- **README.md**：项目定位、快速开始（CMakePresets 一条命令构建）、基线表、模式索引表（链接到各模式 README）、"如何选择变体"决策树。
- **CONTRIBUTING.md**：如何新增一个模式（复制模板目录 → 填 manifest.json → 写 classic + 至少 1 个现代变体 → demo → 测试 → ADR 若涉及取舍）。
- **模式 README**：由 manifest.json 渲染（脚本 `scripts/gen_docs.py`），含意图、适用/不适用、变体清单与取舍、编译依赖特性、相关模式。
- **ADR（架构决策记录）**：`ADR/` 下每条记录"背景—选项—决策—后果"，至少含：工具链基线、Modules 作为可选、flat_map 垫片、为何不用异常做控制流、为何 variant+visit 优先于虚访问者。
- **Doxygen**：`docs/Doxyfile`，从头文件注释生成 API 文档；CI 中可选构建并发布到 Pages。
- **示例代码可编译可运行硬要求**：**任何 demo 必须能在 CI 矩阵全绿通过**，README 中的代码片段必须与实际 `variants/` 文件一致（用 `scripts/check_snippets.py` 抽取校验，或 demo 直接 `#include` 同一份变体头）。禁止"文档里能编译、仓库里没有"的伪代码。

### 8.3 文档与代码的单一事实源

manifest.json 是模式元数据的**唯一事实源**：CMake 用它注册 target 与测试，文档脚本用它渲染 README 与索引，CI 用它决定是否构建某变体。避免"文档说的"与"代码做的"漂移。

---

## 9. 分阶段实施规划（阶段 0 → 6）

### 阶段 0：基线脚手架（1 周）

**目标**：一条命令在 3 平台构建出空壳，CI 全绿。
**交付物**：顶层 CMakeLists.txt、CMakePresets.json（v10）、cmake/（Warnings/Sanitizers/FeatureProbe/Deps/ModulesSupport）、目录骨架、.clang-format、.clang-tidy、CI 三平台空跑、README/CONTRIBUTING 初稿、ADR-0001/0002。
**验收标准**：
- `cmake --preset ci-debug && cmake --build --preset ci-debug && ctest --preset ci-debug` 在 ubuntu-24.04 / windows-2022 / macos-15 全部成功。
- 特性探针输出矩阵打印到配置日志；基线不达标的编译器配置期给出可读错误（非深模板报错）。
- Werror 开启；空 demo 可运行输出 "ok"。

### 阶段 1：兼容层与工具（1 周）

**目标**：`compat` 与 `util` 可用，垫片经探针自动切换。
**交付物**：`compat/{flat_map,mdspan,generator,print}.hpp`（含 sorted_vector_map 回退）、`util/{concepts,type_traits,uuid,assert}.hpp`、config.hpp.in、垫片单测、ADR-0003。
**验收标准**：
- 在 GCC14（无 flat_map）走垫片、GCC15（有）走 std 版本，单测均通过。
- `std::generator` 缺失时切到自写 coroutine 垫片，demo 遍历输出一致。
- concepts 负向编译测试：非法用法确实在编译期被拒绝。

### 阶段 2：创建型 5 模式（2 周）

**目标**：5 模式 × (classic + ≥2 现代变体) 全部可编译可测。
**交付物**：singleton / factory_method / abstract_factory / builder / prototype 的 include + variants（含 builder 的 deducing this 推荐实现）+ demo + 单测 + 各 manifest.json 与 README。
**验收标准**：每模式至少 1 个 demo 运行有输出；单测覆盖生命周期与错误路径；`variant+expected` 版能表达"创建失败"；Builder deducing this 版消除三份重载（代码评审确认）。

### 阶段 3：结构型 7 模式（2–3 周）

**目标**：7 模式完成，Composite 的 generator 遍历、Flyweight 的 flat_map 表落地。
**交付物**：adapter / bridge / composite / decorator / facade / flyweight / proxy 全套 + demo + 单测 + manifest/README。
**验收标准**：Composite 用 `std::generator` 遍历并通过 ranges 组合消费；Flyweight 在垫片/原生两路径下行为一致；Proxy 协程变体可 `co_await` 取真实值。

### 阶段 4：行为型 11 模式（3–4 周）

**目标**：11 模式完成，variant+visit 与 coroutine 变体成体系。
**交付物**：11 模式全套；State/Visitor/Interpreter 的 variant+visit 推荐实现；Iterator/Observer/Chain 的协程变体；Strategy/Command 的 move_only_function 变体；Template Method 的 CRTP+deducing this 变体；demo + 单测 + manifest/README。
**验收标准**：新增 State 必然触发编译期穷尽检查（负向测试）；Observer 协程流可被 ranges 消费；全模式 demo 冒烟测试通过。

### 阶段 5：Modules 变体与文档成型（1–2 周）

**目标**：Modules 作为"可选变体"可构建；文档齐全。
**交付物**：`modules/cpp23p.cppm` + 各模式 `variants/modules.cppm`、ModulesSupport.cmake 完善、Doxygen 配置、模式索引页、ADR 补齐、`scripts/gen_docs.py` 与 `check_snippets.py`。
**验收标准**：`CPP23P_BUILD_MODULES=ON` 在 Ninja+GCC14 / Clang19 / MSVC 14.52 下至少一种组合构建成功；文档索引与 manifest 一致；README 片段与仓库代码一致（脚本校验通过）。

### 阶段 6：硬化与发布（1 周）

**目标**：质量达标，打 v1.0 标签。
**交付物**：覆盖率报告（≥85% 行覆盖）、sanitizer 任务清零、clang-tidy 无新增告警、性能基准（flat_map vs map、variant visit vs 虚分派）、Release 说明、CONTRIBUTING 完善。
**验收标准**：CI 全矩阵绿；asan/ubsan/tsan 无报告；覆盖率达阈值；23 模式 × 变体矩阵与图 2 一致；v1.0 标签与归档。

---

## 10. 风险、开放问题与降级清单

| 风险 | 影响 | 缓解 |
|---|---|---|
| `import std` 无跨编译器一致实现 | 模块版不可移植 | 不进主干，仅实验目标；用传统 include 作主路径 |
| Clang+libstdc++ 版本错配（CI 已知问题） | CI 假失败 | 固定 Clang19+GCC14 组合；或 `--gcc-install-dir` 指明[1] |
| `std::flat_map` 门槛高（GCC15） | 多数环境无原生 | 垫片 sorted_vector_map，配置期打印激活实现 |
| `std::mdspan` GCC16 才完整 | 多维视图不可用 | 降级 `span`+手动索引或参考实现 |
| 模式变体爆炸（23×6≈90）维护成本 | 进度风险 | 变体分"recommended/experimental/baseline"三档，优先交付 recommended |
| Apple Clang 版本号误导 | 门槛误判 | 以实际编译探针为准，不看版本号 |
| 模块扫描拖慢全仓库构建 | 开发体验 | 默认关 `CMAKE_CXX_SCAN_FOR_MODULES`，仅模块 target 开[4][8] |

**明确不确定的点（不写成结论）**：
- `std::print` 在各标准库版本的可用性与 `import std` 的成熟度仍在变动，CI 以探针实测为准。
- 部分特性（如 `std::stacktrace`、部分 ranges 适配器）在 cppreference 标注"部分/实验"，本项目不纳入关键路径。

---

## 引用来源

[1] https://en.cppreference.com/w/cpp/compiler_support/23
> "C++23 core language features ... Explicit object member functions (deducing this) ... GCC 14, Clang 18, MSVC 19.32* (partial)*"

[2] https://cmake.com.cn/cmake/help/v3.31/manual/cmake-presets.7.html
> "version 10 ... 指定版本为 10 或更高的预设文件可以使用键 $comment 在 JSON 对象的任何级别中包含注释"

[3] https://cmake.com.cn/cmake/help/v4.4/manual/cmake-cxxmodules.7.html
> "内部模块分区扩展...只有 MSVC 支持这种区别。其他编译器不支持，并将此类文件视为内部分区单元...所有实现单元源文件都应该只使用 module M;"

[4] https://www.kitware.com/import-cmake-the-experiment-is-over/
> "C++ 20 named modules are now supported in CMake 3.28 and newer ... MSVC 14.34 toolset ... LLVM/Clang 16.0 ... GCC 14"

[5] https://cmake.com.cn/cmake/help/v4.3/release/3.28.html
> "Ninja 生成器和 VS 2022 及更高版本...现已支持 C++ 20 命名模块...MSVC 14.34...LLVM/Clang 16.0...GCC 14"

[6] https://cmake.com.cn/cmake/help/v4.1/policy/CMP0155.html
> "CMP0155 ... 3.28 新增 ... 假定使用C++20或更高版本...源文件可能会import模块,并且必须在编译前进行扫描,除非明确禁用"

[7] https://gcc.gnu.org/pipermail/libstdc++/2025-February/060378.html
> "Improved experimental support for C++23, including: std and std.compat modules ... std::flat_map and std::flat_set."

[8] https://cmake-doc.readthedocs.io/zh-cn/latest/prop_tgt/CXX_SCAN_FOR_MODULES.html
> "CXX_SCAN_FOR_MODULES ... 设置为OFF时,CMake将不会在构建时扫描目标的CXX源"

[9] https://zh.cppreference.com/w/cpp/container/flat_map/flat_map.html
> "flat_map (C++23) ... flat_multimap (C++23) ... mdspan (C++23)"

[10] https://gcc.gnu.org/pipermail/libstdc++-cvs/2024q4/042466.html
> "libstdc: Implement C++23 flat_map (P0429R9)"

[11] https://zh.cppreference.com/index.php?oldid=77736&variant=zh-tw
> "std::mdspan:非所有者的多维数组引用 ... GCC 16, Clang 17(部分), MSVC 19.39"

[12] https://catch2.org/
> "Catch2 supports... C++14 and later... Header-Only... BDD-style tests"

[13] https://cmake.org/cmake/help/v4.1/module/FindGTest.html
> "GTest::gtest ... Target encapsulating the usage requirements of the GoogleTest gtest library"

[14] https://developers.redhat.com/index%2Ephp/blog/2024/04/09/new-c-library-features-gcc-14-155829-13124
> "The new <generator> header provides an std::generator class template... GCC 14 is going to be the system compiler of Fedora 40 and RHEL 10"

[15] https://cppref.cc/docs/cpp/library/compiler_support/23
> "Explicit object member functions (deducing this) ... __cpp_explicit_this_parameter = 202110L ... GCC 14, Clang 18, MSVC 19.32* (VS 2022 17.2) (partial)*"

[16] https://learn.microsoft.com/zh-cn/cpp/overview/compiler-versions?view=msvc-180
> "从 Visual Studio 2026 开始，MSVC 版本控制与 Visual Studio 版本控制分离"；"14.50 / _MSC_VER 1950 … 14.51 / 1951 … 14.52 / 1952"；"新的 MSVC 版本-14.51/1951、14.52/1952 等，每六个月发货一次"

[17] https://learn.microsoft.com/zh-cn/cpp/overview/what-s-new-for-msvc?view=msvc-180
> "2025 年 11 月发布的 Visual Studio 2026 版本 18.0 中引入…随附了适用于 MSBuild C++ 项目的 v145 平台工具集、MSVC 生成工具版本 14.50"；"若要访问所有新的语言特性，请通过 /std:c++latest 进行构建。或者…使用 /std:c++23preview"

[18] https://devblogs.microsoft.com/cppblog/msvc-build-tools-version-14-52-now-generally-available
> "14.52 … available with Visual Studio 2026 version 18.12 on the Stable Channel and Visual Studio 2026 LTSC version 18.11, both released on November 10"；"C++23 is ready for production use through /std:c++23, and the Standard Library is C++23 feature complete"；"14.52 greatly improves the reliability of C++ modules"

[19] https://devblogs.microsoft.com/cppblog?p=36397
> "C++23 Support in MSVC Build Tools 14.51…Once the remaining C++23 features are completed, the /std:c++23 switch will be added in upcoming MSVC Build Tools 14.52 Preview releases. At that point in time, /std:c++23preview will be deprecated"

[20] https://cmake.com.cn/cmake/help/v4.3/generator/Visual%20Studio%2018%202026.html
> "Visual Studio 18 2026…版本 4.2 中添加"；"默认情况下，会选择随 VS 18 2026 附带的 v145 工具集"

[21] https://cmake.org/cmake/help/latest/variable/MSVC_TOOLSET_VERSION.html
> "145 VS 2026 (18.0)"；"Compiler versions newer than those known to CMake will be reported as the latest known toolset version"

[22] https://learn.microsoft.com/zh-cn/cpp/error-messages/compiler-warnings/compiler-warnings-by-compiler-version
> "MSVC 版本 14.52 | 19.52；MSVC 版本 14.51 | 19.51；Visual Studio 2026 版本 18.0 | 19.45"；"Visual Studio 2022 版本 17.9 | 19.39"

[23] https://github.com/microsoft/STL （tag `msvc-build-tools-14.52`）
> "MSVC Build Tools 14.52 — This shipped in VS 2026 18.12. The STL is C++23 feature complete."

[24] https://learn.microsoft.com/zh-cn/cpp/overview/msvc-conformance-improvements?view=msvc-140
> "MSVC 生成工具 v14.50 … 此版本首先随 Visual Studio 2026 版本 18.0 一起提供，包括 MSVC 编译器版本 19.50"；"MSVC 生成工具 v14.51 中的 C++23 支持"

> 口径说明：[1][11][15] 中的「MSVC 19.32*/19.39/19.40+」是 VS2022 时代的**编译器版本号**口径，仍可作历史最低门槛参考；本规划已采纳 [16][17][18][19][24] 的 VS2026 新口径（生成工具 14.5x ↔ 编译器 19.5x ↔ `_MSC_VER` 195x）。[22] 中「VS 2026 18.0 | 19.45」属按 IDE 版本记法的另一张表，与 [16][24] 的 19.50 不一致，故 CI 用 `_MSC_VER` / `MSVC_TOOLSET_VERSION` 断言实际工具集，而非比对编译器版本号。

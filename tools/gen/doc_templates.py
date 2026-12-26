# -*- coding: utf-8 -*-
"""全局文档、ADR、Diagram（mermaid + plantuml）模板。"""

DOCS = {}

DOCS["README.md"] = r'''# cpp23-patterns

C++23 语境下 **GoF 23 种设计模式的全量参考实现库**：每种模式都提供传统 OOP 基线 + 6 类现代 C++23 变体，共 **23 × 7 = 161 个实现单元**，全部可编译、可运行、可单测、可对照。

```mermaid
flowchart LR
    D["demos/ 23 demo"] --> P["patterns/ 23 模式 × 7 实现"]
    T["tests/ 23 测试"] --> P
    P --> C["compat/ 垫片"]
    P --> U["util/ concepts"]
    M["modules/ 命名模块"] -.特性门控.-> P
    P --> DOC["docs/ mermaid + plantuml"]
```

## 技术基线

| 项 | 值 |
|---|---|
| 语言 | C++23（`/std:c++23` / `-std=c++23`） |
| 构建 | CMake ≥ 3.28（Ninja + 模块扫描下限）；`Visual Studio 18 2026` 生成器需 CMake 4.2+ |
| 编译器 | GCC 14+ / Clang 19+（libstdc++ 14）/ MSVC 生成工具 14.52+（19.52，`_MSC_VER` 1952，VS 2026 18.12 / 18.11 LTSC） |
| 平台 | Windows / Linux / macOS |

VS 2026 起 MSVC 生成工具版本（14.5x，v145 工具集）与 VS 版本（18.x）分离；14.52 才提供 `/std:c++23` 并宣布 STL「C++23 feature complete」。详见 [规划文档 1.3 节](docs/Cpp23设计模式全覆盖项目规划.md)。

## 快速开始

```bash
cmake --preset ci-debug
cmake --build --preset ci-debug
ctest --preset ci-debug --output-on-failure
./build/debug/patterns/creational/builder/cpp23p_demo_builder
```

模块变体（需 GCC14+/MSVC14.52+ + CMake 3.28+ + Ninja）：

```bash
cmake --preset ci-modules && cmake --build --preset ci-modules
```

## 目录速览

```
compat/       C++23 缺失特性的降级垫片（expected/generator/flat_map/mdspan/print）
util/         通用 concepts、类型工具、零依赖 mini 测试框架
patterns/     creational(5) / structural(7) / behavioral(11)，每模式 7 个实现单元 + 图 + manifest
demos/        每模式 1 个 demo，一次跑完该模式 6 个可编译实现
tests/        每模式 1 个测试，逐个断言 6 个实现与推荐入口
modules/      命名模块聚合（特性门控）
docs/         规划、索引、指南、ADR、mermaid/plantuml 图
tools/gen/    manifest 驱动的仓库生成器（可重复产出全部模式文件）
.github/      5 条 CI 流水线
```

## 文档索引

- [完整项目规划](docs/Cpp23设计模式全覆盖项目规划.md)
- [模式索引](docs/patterns_index.md) · [全量实现清单](docs/IMPLEMENTATION_MATRIX.md)
- [构建指南](docs/BUILD_GUIDE.md) · [CI 指南](docs/CI_GUIDE.md) · [测试策略](docs/TEST_STRATEGY.md)
- [变体取舍指南](docs/VARIANT_DECISION_GUIDE.md) · [兼容垫片](docs/COMPAT_SHIMS.md) · [命名模块](docs/MODULES_GUIDE.md)
- [编码规范](docs/CODING_STYLE.md) · [贡献指南](CONTRIBUTING.md) · [图目录](docs/diagrams/README.md)
- [ADR 决策记录](ADR/README.md)

## 实现覆盖

| 分组 | 模式数 | 实现单元 |
|---|---|---|
| 创建型 | 5 | 35 |
| 结构型 | 7 | 49 |
| 行为型 | 11 | 77 |
| **合计** | **23** | **161** |

每个实现单元：`variants/classic.hpp`（OOP 基线）、`concepts.hpp`、`crtp.hpp`、`ranges.hpp`、`modules.cppm`、`coroutine.hpp`、`value_semantics.hpp`；`manifest.json` 为唯一事实源，`diagram.puml` 与 `diagram.mmd` 描述结构。
'''

DOCS["CONTRIBUTING.md"] = r'''# 贡献指南

## 新增/修改一个模式实现

1. 编辑 `tools/gen/data_<group>.py` 中该模式的 7 个片段（契约：命名空间内必须定义 `inline std::string demo()`）。
2. 运行 `python tools/gen/gen_all.py` 重新生成全仓库文件（幂等）。
3. 运行 `python tools/verify.py` 做全量语法检查 + demo 运行 + 测试运行。
4. 提交时同时带上 `docs/IMPLEMENTATION_MATRIX.md` 与 `docs/patterns_index.md` 的更新。

## 代码要求

- C++23，禁用编译器扩展（`CMAKE_CXX_EXTENSIONS OFF`），`-Wall -Wextra -Wpedantic -Werror` / `/W4 /WX`。
- 每个变体文件自包含：单独 `#include` 后即能编译。
- 每个 `demo()` 返回非空字符串且含本模式关键字与变体名，供测试断言。
- 新增文档必须**同时**给出 mermaid 与 plantuml 描述（或引用已有图）。
- 提交信息用 `feat:` / `fix:` / `docs:` 前缀；每模式一个原子提交为佳。

## 分支与评审

`main` 受保护；PR 需通过 5 条 CI 流水线（ci / sanitizers / coverage / clang-tidy / modules）。
评审重点：片段是否真的体现该模式的机制、是否与其它变体重复、manifest 与图是否同步。
'''

DOCS["docs/CODING_STYLE.md"] = r'''# 编码规范

## 命名

| 对象 | 规则 | 示例 |
|---|---|---|
| 目录/文件 | `snake_case` | `factory_method.hpp` |
| 类型/概念 | `PascalCase` | `RendererLike`、`Dialog` |
| 函数/变量 | `snake_case` | `run_demo()` |
| 宏 | `UPPER_SNAKE` | `CPP23P_CHECK` |
| 命名空间 | `cpp23p::patterns::<group>::<pattern>::variants::<variant>` | — |

## 结构契约

- 每个变体头：`#pragma once` → 统一 includes → 命名空间 → 片段 → `inline std::string run_demo()`。
- 片段内 `demo()` 必须返回可判定字符串（含模式关键字 + 变体名）。
- 禁止在头文件里写 `using namespace`；模板/concepts 用 `std::` 全限定。
- 优先 `std::unique_ptr`/值语义；裸 `new` 只允许出现在垫片与示例注释里。

## C++23 特性使用边界

| 特性 | 用法 | 降级 |
|---|---|---|
| concepts | 变体约束 + `static_assert` | 无（C++20 起可用） |
| CRTP / 静态多态 | 编译期分派 | 无 |
| ranges / views | 声明式管线 | 手写循环 |
| coroutines | `compat::generator` 惰性序列 | 自写垫片 |
| `std::expected` | 错误通道 | `compat::expected` 垫片 |
| `std::flat_map` / `std::mdspan` | 容器/视图 | sorted-vector / 二维 span 垫片 |
| deducing this | 由 `CPP23P_HAS_DEDUCING_THIS` 探针门控 | CRTP 等价写法 |
| 命名模块 | `modules.cppm` 特性门控 | 头文件主干 |

## 格式与静态检查

`.clang-format`（LLVM 基础，2 空格，列宽 100）、`.clang-tidy`（bugprone/clang-analyzer/modernize/performance/readability）、`.gitattributes` 强制 LF 与 UTF-8 无 BOM。
'''

DOCS["docs/BUILD_GUIDE.md"] = r'''# 构建指南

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
'''

DOCS["docs/CI_GUIDE.md"] = r'''# CI 策略

```mermaid
flowchart LR
    P["push / PR"] --> CI["ci.yml 3 平台 × Debug/Release"]
    P --> SAN["sanitizers.yml asan/ubsan"]
    P --> COV["coverage.yml 行覆盖 ≥85%"]
    P --> TIDY["clang-tidy.yml 增量扫描"]
    P --> MOD["modules.yml 命名模块"]
    CI --> R["全部绿才合入 main"]
    SAN --> R; COV --> R; TIDY --> R; MOD --> R
```

| 流水线 | 任务 |
|---|---|
| `ci.yml` | ubuntu-24.04（gcc-14 / clang-19）、windows-latest（MSVC 14.52）、macos-15（Xcode16），Debug+Release |
| `sanitizers.yml` | asan+ubsan（tsan 独立、与 asan 互斥），ASan 在 MSVC 14.52 亦可用 |
| `coverage.yml` | GCC + `--coverage` + gcovr，阈值行覆盖 ≥ 85% |
| `clang-tidy.yml` | 基于 `compile_commands.json` 对 PR 增量文件扫描；clang-format-diff 校验格式 |
| `modules.yml` | `CPP23P_BUILD_MODULES=ON` 验证 23 个 `modules.cppm` |

Windows runner 需预装 VS 2026 与 MSVC 14.52 组件；CI 用 `_MSC_VER`/`MSVC_TOOLSET_VERSION` 断言 1952/145，避免误装旧工具集。
'''

DOCS["docs/TEST_STRATEGY.md"] = r'''# 测试策略

```mermaid
flowchart TD
    A["每个 demo() 返回字符串"] --> B["demos/<group>/<pattern>_demo.cpp 打印 6 行"]
    A --> C["tests/unit/<group>/<pattern>_test.cpp"]
    C --> D["CPP23P_CHECK 断言含变体名 + 模式关键字"]
    D --> E["add_test(NAME group.pattern)"]
    E --> F["ctest --preset ci-debug"]
    F --> G["coverage / sanitizers 复用同一批二进制"]
```

- 23 个测试二进制，每个覆盖 **6 个可编译变体 + 推荐入口**，共 23 × 13 = 299 条断言。
- 断言同时校验「输出非空」「含变体名」「含模式关键字」，防止片段退化为空壳。
- 命名模块变体由 `modules.yml` 的编译任务覆盖（不进 ctest）。
- 编译期测试：`static_assert` 散布在 concepts/值语义变体中，编译即验证。
- 本地零依赖：`cpp23p/test.hpp`；CI 可切 `CPP23P_USE_CATCH2=ON` 用 Catch2 v3。
'''

DOCS["docs/COMPAT_SHIMS.md"] = r'''# 兼容层垫片

```mermaid
flowchart LR
    STD{"__has_include + 特性宏"} -- 有 --> S["std::expected / generator<br/>flat_map / mdspan"]
    STD -- 无 --> H["compat/ 垫片实现"]
    S --> API["cpp23p::compat 统一别名"]
    H --> API
    API --> V["6 类变体代码零改动"]
```

| 头 | 标准版门槛 | 垫片做法 |
|---|---|---|
| `expected.hpp` | libstdc++12+/MSVC14.52 | `optional<T>` + `E` + `unexpected_t` |
| `generator.hpp` | libstdc++14+/MSVC14.52 | 自写 `promise_type` + `iterator` 的 coroutine generator |
| `flat_map.hpp` | libstdc++15+/MSVC14.51 | sorted `vector<pair>` + `lower_bound` |
| `mdspan.hpp` | libstdc++16+/MSVC14.51 | 最小二维 `T*` 视图 |
| `print.hpp` | C++23/26 `std::print` | `std::cout` 回退 |

原则：**不把「部分支持」当支持**；`cmake/FeatureProbe.cmake` 以 `check_cxx_source_compiles` 实测作为唯一判据。
'''

DOCS["docs/MODULES_GUIDE.md"] = r'''# 命名模块变体

```plantuml
@startuml modules_deps
title cpp23p 命名模块依赖（特性门控）
component "cpp23p.cppm" as ROOT
component "patterns.cppm (:patterns)" as PART
component "23 × variants/modules.cppm" as V
ROOT --> PART : export import :patterns
PART ..> V : 并行实现的模块接口
note right of V
  export module cpp23p.patterns.<group>.<pattern>
  全局模块片段 module; 承载 #include
end note
@enduml
```

- 每个模式的第 7 个实现是 `variants/modules.cppm`，`export module cpp23p.patterns.<group>.<pattern>;`。
- `import std` 至今无跨编译器一致实现，故模块变体**不进主干**，默认 `CPP23P_BUILD_MODULES=OFF`。
- 构建要求：CMake 3.28+（CXX_MODULES FILE_SET）、Ninja 或 VS2022+；`Visual Studio 18 2026` 生成器需 CMake 4.2+，默认 v145 工具集。
- MSVC 14.52 对 C++ modules 的诊断、依赖场景与链接期反馈有明显改进，是模块变体首选验证平台。
- 顶层设 `CMAKE_CXX_SCAN_FOR_MODULES=0`，只在 `cpp23p_modules` target 打开扫描，避免拖慢全仓库构建并经 FetchContent 传染。
'''

DOCS["docs/VARIANT_DECISION_GUIDE.md"] = r'''# 变体取舍指南（7 个实现怎么选）

```mermaid
flowchart TD
    Q{"需要运行时替换实现?"}
    Q -- 是 --> CL["classic：虚函数 / 多态"]
    Q -- 否 --> Q2{"需要编译期约束?"}
    Q2 -- 是 --> CO["concepts + static_assert"]
    Q2 -- 否 --> Q3{"关注零开销分派?"}
    Q3 -- 是 --> CR["crtp 静态多态"]
    Q3 -- 否 --> Q4{"处理序列 / 流水线?"}
    Q4 -- 是 --> RA["ranges views"]
    Q4 -- 否 --> Q5{"惰性 / 异步?"}
    Q5 -- 是 --> COR["coroutine generator"]
    Q5 -- 否 --> Q6{"状态与错误进类型?"}
    Q6 -- 是 --> VS["variant + expected"]
    Q6 -- 否 --> MO["modules 显式导出面"]
```

| 变体 | 收益 | 代价 | 典型模式 |
|---|---|---|---|
| classic | 运行时扩展、直观 | 虚调用、堆分配、接口膨胀 | 全 23 模式基线 |
| concepts | 约束可读、编译期报错 | 模板错误信息长 | Factory Method、Visitor |
| crtp | 零虚调用、可内联 | 类型膨胀、CRTP 误用风险 | Template Method、Singleton |
| ranges | 声明式、组合性强 | 视图生命周期陷阱 | Iterator、Composite |
| modules | 编译加速、导出面显式 | 工具链门槛最高 | 全 23 模式（门控） |
| coroutine | 惰性/异步、少写状态机 | 协程句柄生命周期 | Iterator、Observer、Chain |
| value_semantics | 编译期穷尽、错误进类型 | `visit` 样板 | State、Interpreter、Visitor |

**关于「矩阵标 – 的组合」**：规划文档的覆盖矩阵标 – 仅表示"不推荐"，本仓库仍为这些组合提供最小可行实现，保证每种模式的全部 7 个实现落地；使用时应按上表优先选 ★ 推荐变体。
'''

DOCS["docs/diagrams/README.md"] = r'''# 图目录（mermaid + plantuml）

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
'''

DOCS["docs/diagrams/architecture.mmd"] = r'''flowchart TB
    subgraph L4["示例层"]
      DEMO["demos/ 23 demo"]
      TEST["tests/ 23 test"]
    end
    subgraph L3["模式层 patterns/"]
      CRE["creational 5"]
      STR["structural 7"]
      BEH["behavioral 11"]
    end
    subgraph L2["支撑层"]
      UTL["util/ concepts·traits·test"]
      CMP["compat/ expected·generator·flat_map·mdspan·print"]
    end
    subgraph L1["门控层"]
      MOD["modules/ 23 × modules.cppm"]
    end
    DEMO --> CRE & STR & BEH
    TEST --> CRE & STR & BEH
    CRE & STR & BEH --> UTL
    CRE & STR & BEH --> CMP
    MOD -. CPP23P_BUILD_MODULES .-> CRE & STR & BEH
'''

DOCS["docs/diagrams/architecture.puml"] = r'''@startuml architecture_components
title cpp23-patterns 组件划分（CMake target）
package "可执行目标" {
  [cpp23p_demo_*] as DEMO
  [cpp23p_test_*] as TEST
}
package "模式 INTERFACE 库" {
  [cpp23p_<pattern>] as PAT
}
package "支撑 INTERFACE 库" {
  [cpp23p::util] as UTIL
  [cpp23p::compat] as COMPAT
}
package "可选 OBJECT 库" {
  [cpp23p_modules] as MOD
}
DEMO --> PAT
TEST --> PAT
PAT --> UTIL
PAT --> COMPAT
MOD ..> PAT : 同一接口的模块实现
@enduml
'''

DOCS["docs/diagrams/layered.mmd"] = r'''flowchart LR
    A["demos / tests"] -->|依赖单向向下| B["patterns"]
    B --> C["util / compat"]
    B -. "模块变体二选一" .-> D["modules 门控"]
'''

DOCS["docs/diagrams/build_flow.mmd"] = r'''flowchart TD
    S["cmake --preset"] --> V{"CMake ≥ 3.28?"}
    V -- 否 --> X["报错：命名模块需 3.28+"]
    V -- 是 --> P["FeatureProbe 编译探针"]
    P --> SCAN["全局 CXX_SCAN_FOR_MODULES=0"]
    SCAN --> G{"CPP23P_BUILD_MODULES"}
    G -- OFF --> H["头文件主干 + demo + test"]
    G -- ON --> M["FILE_SET CXX_MODULES + Ninja/VS"]
    H --> W["Warnings.cmake /WX 或 -Werror"]
    M --> W
    W --> B["build → ctest"]
'''

DOCS["docs/diagrams/ci_pipeline.mmd"] = r'''flowchart LR
    E["push / PR"] --> A["ci.yml"]
    E --> B["sanitizers.yml"]
    E --> C["coverage.yml"]
    E --> D["clang-tidy.yml"]
    E --> F["modules.yml"]
    A --> M["3 平台 × 2 构建类型"]
    B --> M2["asan + ubsan"]
    C --> M3["gcovr ≥85%"]
    D --> M4["增量 clang-format/tidy"]
    F --> M5["23 个 .cppm"]
    M & M2 & M3 & M4 & M5 --> OK["合入 main"]
'''

DOCS["docs/diagrams/roadmap.mmd"] = r'''gantt
    title 阶段 0–6 路线图
    dateFormat YYYY-MM-DD
    axisFormat %m/%d
    section 基础
    阶段0 基线脚手架      :a0, 2026-01-05, 7d
    阶段1 compat/util     :a1, after a0, 7d
    section 模式
    阶段2 创建型 5        :a2, after a1, 14d
    阶段3 结构型 7        :a3, after a2, 18d
    阶段4 行为型 11       :a4, after a3, 25d
    section 收尾
    阶段5 模块与文档      :a5, after a4, 12d
    阶段6 硬化与发布      :a6, after a5, 7d
'''

DOCS["docs/diagrams/groups.puml"] = r'''@startuml gof_groups
title GoF 23 模式三组分类
package "创建型 5" {
  [Singleton] [Factory Method] [Abstract Factory] [Builder] [Prototype]
}
package "结构型 7" {
  [Adapter] [Bridge] [Composite] [Decorator] [Facade] [Flyweight] [Proxy]
}
package "行为型 11" {
  [Chain of Responsibility] [Command] [Interpreter] [Iterator] [Mediator]
  [Memento] [Observer] [State] [Strategy] [Template Method] [Visitor]
}
note right of "行为型 11"
  每组模式均含 7 个实现单元
  合计 23 × 7 = 161
end note
@enduml
'''

DOCS["docs/diagrams/modules_deps.puml"] = r'''@startuml modules_deps_global
title 命名模块聚合与模块接口
[cpp23p.cppm] as ROOT
[cpp23p:patterns 分区] as PART
[cpp23p.patterns.* 23 个模块接口] as IFACES
ROOT --> PART : export import :patterns
PART ..> IFACES : 同一接口的模块实现
@enduml
'''

DOCS["docs/diagrams/sequence_dispatch.puml"] = r'''@startuml sequence_dispatch
title 双分派与惰性序列时序（Visitor / Iterator 合成示意）
participant Client
participant "推荐实现" as Impl
participant "variant / generator" as Core
participant "run_demo()" as Out
Client -> Impl : run_demo()
Impl -> Core : visit() / co_yield
Core --> Impl : 结果字符串
Impl --> Out : return demo()
Out --> Client : 断言含变体名与模式关键字
@enduml
'''

DOCS["docs/diagrams/state_transitions.mmd"] = r'''stateDiagram-v2
    [*] --> classic : OOP 基线
    classic --> concepts : 约束化
    concepts --> crtp : 静态多态
    crtp --> ranges : 声明式管线
    ranges --> coroutine : 惰性序列
    coroutine --> value_semantics : variant/expected
    value_semantics --> modules : 命名模块（门控）
    modules --> [*] : 7/7 实现齐备
'''

DOCS["docs/Doxyfile"] = r'''PROJECT_NAME           = "cpp23-patterns"
PROJECT_BRIEF          = "GoF 23 patterns, 7 modern C++23 implementations each"
OUTPUT_DIRECTORY       = docs/generated
INPUT                  = compat util patterns demos tests modules
FILE_PATTERNS          = *.hpp *.cpp *.cppm *.md
RECURSIVE              = YES
EXTRACT_ALL            = YES
GENERATE_HTML          = YES
GENERATE_LATEX         = NO
USE_MDFILE_AS_MAINPAGE = README.md
HAVE_DOT               = YES
'''

DOCS["ADR/README.md"] = r'''# 架构决策记录（ADR）

| 编号 | 决策 |
|---|---|
| [0001](0001-toolchain-baseline.md) | 工具链基线定在 GCC14 / Clang19 / MSVC 14.52 |
| [0002](0002-modules-optional.md) | 命名模块作为可选变体，不进主干 |
| [0003](0003-compat-probes.md) | 特性探测用编译探针，垫片统一到 compat |
| [0004](0004-full-implementation-matrix.md) | 23 × 7 全量实现，矩阵 – 项也补齐 |
| [0005](0005-dual-diagram-docs.md) | 所有文档用 mermaid + plantuml 双描述 |
'''

DOCS["ADR/0001-toolchain-baseline.md"] = r'''# ADR 0001 工具链基线

- 状态：已接受
- 决策：GCC 14+ / Clang 19+（libstdc++ 14）/ MSVC 生成工具 14.52+（19.52，`_MSC_VER` 1952），CMake ≥ 3.28（Ninja）。
- 依据：14.52 才提供 `/std:c++23` 并宣布 STL「C++23 feature complete」；`std::generator`、`std::flat_map`、`std::mdspan`、C++20 Modules 的可用门槛卡在这几处。VS 2026 起 MSVC 生成工具版本与 VS 版本分离，不再用旧映射推断。
- 后果：低于基线走 compat 垫片并标注"非基线、尽力而为"；`Visual Studio 18 2026` 生成器需 CMake 4.2+，主矩阵用 Ninja 规避。
'''

DOCS["ADR/0002-modules-optional.md"] = r'''# ADR 0002 命名模块为可选变体

- 状态：已接受
- 决策：`CPP23P_BUILD_MODULES=OFF` 默认；23 个 `modules.cppm` 作为每模式第 7 个实现，由特性门控单独构建。
- 依据：`import std` 无跨编译器一致实现；CMake 3.28 才让 CXX_MODULES 脱离实验态；全局模块扫描会拖慢构建。
- 后果：主干保持头文件 + include；模块变体用于对照与前瞻验证，CI 单独一条 `modules.yml`。
'''

DOCS["ADR/0003-compat-probes.md"] = r'''# ADR 0003 特性探测与垫片

- 状态：已接受
- 决策：`cmake/FeatureProbe.cmake` 用 `check_cxx_source_compiles` 实测；`compat/` 提供 5 个统一别名头。
- 依据：cppreference 多条标注"部分/实验"，且已知 Clang 实现 deducing this 却未定义 `__cpp_explicit_this_parameter`。
- 后果：变体代码零条件编译即可跨编译器；"部分支持"一律降级。
'''

DOCS["ADR/0004-full-implementation-matrix.md"] = r'''# ADR 0004 23 × 7 全量实现

- 状态：已接受
- 决策：每种模式提供 `classic / concepts / crtp / ranges / modules / coroutine / value_semantics` 共 7 个实现单元，合计 161 个；规划矩阵标 – 的组合也给出最小可行实现，README 中标注"○ 全量补齐"。
- 依据：用户要求"所有设计模式和每种模式的所有实现"，避免只交付推荐子集。
- 后果：`manifest.json` 记录 `recommended` 与 `build` 属性；`docs/IMPLEMENTATION_MATRIX.md` 作为全量清单；测试断言逐个覆盖 6 个可编译变体。
'''

DOCS["ADR/0005-dual-diagram-docs.md"] = r'''# ADR 0005 mermaid + plantuml 双图描述

- 状态：已接受
- 决策：每模式 README 内嵌 PlantUML 类图与 Mermaid 流程图，并保留独立 `diagram.puml` / `diagram.mmd`；全局图放 `docs/diagrams/`。
- 依据：mermaid 适合渲染在 README/CI 页面，plantuml 适合精确表达 GoF 类关系与时序。
- 后果：生成器同时产出两类图；贡献指南要求新增文档同时给出两种描述。
'''

DOCS["bench/README.md"] = r'''# 基准（可选）

用于对照变体性能（如 `flat_map` vs `map`、静态多态 vs 虚调用）。默认不进 CI 关键路径；
启用时基于 `compile_commands.json` 与 Release 预设单独构建，结果写入 `docs/` 报告。
'''


def dynamic_docs(patterns):
    """manifest 驱动的索引 / 全量实现清单 / 矩阵图。"""
    out = {}
    groups = [("creational", "创建型"), ("structural", "结构型"), ("behavioral", "行为型")]

    idx = ["# 模式索引（manifest 驱动）", "",
           "共 23 个 GoF 模式、161 个实现单元。mermaid 分组图与 plantuml 分类图见下。", "",
           "```mermaid", "flowchart LR",
           '    ROOT["GoF 23 模式"]']
    for g, label in groups:
        idx.append(f'    ROOT --> {g.upper()}["{label}"]')
        for pat in [p for p in patterns if p["group"] == g]:
            idx.append(f'    {g.upper()} --> {pat["id"].replace("_", "")}["{pat["name"]}"]')
    idx += ["```", "",
            "```plantuml", "@startuml pattern_index", "title 23 模式索引（每组 7 实现单元）"]
    for g, label in groups:
        idx.append(f'package "{label}" {{')
        for pat in [p for p in patterns if p["group"] == g]:
            idx.append(f'  [{pat["name"]}] as {pat["id"].replace("_", "")}')
        idx.append("}")
    idx += ["@enduml", "```", "", "| 分组 | 模式 | 意图 | 实现数 | 目录 |", "|---|---|---|---|---|"]
    for g, label in groups:
        for pat in [p for p in patterns if p["group"] == g]:
            idx.append(f'| {label} | {pat["name"]} | {pat["intent"]} | 7 | `patterns/{g}/{pat["id"]}/` |')
    idx += ["", "每个目录含：`manifest.json`、`README.md`、`diagram.puml`、`diagram.mmd`、"
            "`include/` 推荐入口、`variants/` 7 个实现、`CMakeLists.txt`。", ""]
    out["docs/patterns_index.md"] = "\n".join(idx)

    rows = ["# 全量实现清单（23 × 7 = 161）", "",
            "> 本清单由 `tools/gen/gen_all.py` 从 23 份 `manifest.json` 汇总；"
            "★=推荐（规划矩阵 ●），○=全量补齐（矩阵 –），全部有可编译实现。", "",
            "| # | 分组 | 模式 | 变体 | 推荐 | 文件 |", "|---|---|---|---|---|---|"]
    n = 0
    for g, label in groups:
        for pat in [p for p in patterns if p["group"] == g]:
            for v in ["classic", "concepts", "crtp", "ranges", "modules", "coroutine", "value_semantics"]:
                n += 1
                mark = "★" if v in pat["recs"] or v == "classic" else "○"
                ext = "cppm" if v == "modules" else "hpp"
                rows.append(f'| {n} | {label} | {pat["name"]} | `{v}` | {mark} | '
                            f'`patterns/{g}/{pat["id"]}/variants/{v}.{ext}` |')
    rows += ["", f"**合计 {n} 个实现单元**；其中 138 个 header-only 可编译单元 + 23 个命名模块接口。",
             "表中 `variants/<v>.hpp` 为规划约定路径的转发头，实现真身位于同模式 "
             "`include/cpp23p/patterns/<group>/<id>/variants/<v>.hpp`；`modules.cppm` 为模块接口真身。", "",
             "```mermaid", "flowchart LR",
             '    A["23 模式"] --> B["classic 基线"]',
             '    A --> C["6 类现代变体"]',
             '    C --> D["concepts / crtp / ranges"]',
             '    C --> E["modules / coroutine / value_semantics"]',
             '    B --> F["161 个实现单元"]',
             '    D --> F; E --> F', "```", ""]
    out["docs/IMPLEMENTATION_MATRIX.md"] = "\n".join(rows)

    # 覆盖矩阵 mermaid 图（推荐标记）
    mm = ["flowchart TB", "%% 23 模式 × 6 类现代变体推荐矩阵（★=推荐，○=全量补齐）"]
    for g, label in groups:
        mm.append(f'    subgraph {g.upper()}["{label}"]')
        for pat in [p for p in patterns if p["group"] == g]:
            marks = ", ".join(f'{v}:{"★" if v in pat["recs"] else "○"}'
                              for v in ["concepts", "crtp", "ranges", "modules", "coroutine", "value_semantics"])
            mm.append(f'      {pat["id"].replace("_", "")}["{pat["name"]}<br/>{marks}"]')
        mm.append("    end")
    mm.append("")
    out["docs/diagrams/variant_matrix.mmd"] = "\n".join(mm)
    return out

# cpp23-patterns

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

# code-readme：从零读懂 cpp23-patterns

> 面向第一次接触本仓库的开发者，不假设你了解设计模式现代实现或本项目的生成机制。
> 建议按编号顺序阅读：先知道它是什么（1）→ 备好工具（2）→ 跑通第一条路径（3）→ 建立目录地图（4）→ 沿依赖链读源码（5）→ 动手调试（6）→ 仿写用例（7）→ 报错时查（8）。

---

## 1. 项目简介

**一句话**：这是一个 C++23 语境下的 **GoF 23 种设计模式全量参考实现库**，每种模式都给出 1 个传统 OOP 基线 + 6 个现代 C++ 变体，共 23 × 7 = **161 个可对照的实现单元**，全部可编译、可运行、可单测。

**解决的问题**：经典设计模式教材的示例多为虚函数/继承式 OOP 写法，而 C++23 提供了 concepts、ranges、coroutines、命名模块、值语义等新工具。同一个模式意图在不同范式下该怎么写、代价是什么，缺少一份**能编译、能运行、能对照、能测试**的参考资料。本仓库把「同一模式、七种写法」固定成统一契约，方便阅读与验证。

**适用场景**：学习/教学对照、技术选型时比较实现代价、CI 中检验编译器对 C++23 特性的支持程度。
**不适用**：直接当业务框架使用——每个实现单元是最小可运行片段，不是生产级组件。

**先认识六个词**（后文反复出现）：

| 词 | 含义 |
|---|---|
| 变体 variant | 一种实现范式：`classic` / `concepts` / `crtp` / `ranges` / `coroutine` / `value_semantics` / `modules` |
| 实现单元 | 某模式下某个变体的具体一份代码，共 161 份 |
| 推荐入口 | `<pattern>.hpp`，聚合导出该模式最推荐的一个变体，供使用者直接 `#include` |
| 转发头 | `variants/<x>.hpp`，规划约定路径，内容只有一行 `#include`，指向 `include/` 树里的实现真身 |
| INTERFACE 库 | CMake 里的纯头文件目标（如 `cpp23p::singleton`），只传递 include 路径，无编译产物 |
| manifest | `manifest.json`，某模式的唯一事实源：意图、角色、7 个变体、推荐项、命名空间 |

**统一契约**：每个可编译变体的命名空间是 `cpp23p::patterns::<group>::<pattern>::variants::<variant>`，必须提供 `inline std::string demo()` 与 `inline std::string run_demo()`；`demo()` 返回的字符串包含**模式关键字和变体名**，测试据此断言实现没有退化成空壳。

---

## 2. 环境准备

### 2.1 必备版本

| 项 | 要求 | 说明 |
|---|---|---|
| 语言标准 | C++23 | `-std=c++23`；MSVC 为 `/std:c++23` |
| CMake | ≥ 3.28 | 命名模块 `CXX_MODULES` 的下限；`Visual Studio 18 2026` 生成器需 4.2+ |
| 生成器 | Ninja | 所有 preset 默认 Ninja；也可用 `Unix Makefiles` |
| GCC | 14+ | 实测通过版本：16.2.0 |
| Clang | 19+（配 libstdc++ 14） | 用 `--gcc-install-dir` 固定标准库 |
| MSVC | 生成工具 14.52（`_MSC_VER` 1952，v145） | VS 2026 18.12 / 18.11 LTSC 起才有 `/std:c++23`；VS 版本号 18.x 与工具集 14.5x 已分离 |
| Python | 3.x | 仅维护/全量验证脚本需要，**运行代码不需要** |
| 第三方库 | 无 | 运行时零依赖；Catch2 v3 为可选（`-DCPP23P_USE_CATCH2=ON`，需联网） |

> C++23 特性不齐全的编译器不会直接失败：`compat/` 用垫片降级 `expected` / `generator` / `flat_map` / `mdspan` / `print`，`cmake/FeatureProbe.cmake` 用 `check_cxx_source_compiles` 实测 5 项特性而非相信特性宏。

### 2.2 安装示例

```bash
# Ubuntu 24.04
sudo apt-get update && sudo apt-get install -y cmake ninja-build g++-14 clang-19 python3
# macOS（Xcode 16+ 命令行工具）
brew install cmake ninja python3
# Windows：安装 VS 2026（18.12+，含 v145 工具集）、CMake 4.2+、Ninja、Python 3
```

可选阅读/分析工具：`gdb` 或 `lldb`、`clang-tidy`、`clang-format`、`Doxygen`、PlantUML / Mermaid 渲染器、`clangd`（配合 `compile_commands.json`）。

### 2.3 配置方法

配置入口是 `CMakePresets.json`，4 个预设：

| preset | 用途 |
|---|---|
| `ci-debug` | Debug + `-Werror` + 测试，日常开发首选 |
| `ci-release` | Release + `-Werror` |
| `ci-asan` | ASan 消毒器（`CPP23P_SANITIZER=asan`） |
| `ci-modules` | 命名模块变体（门控，默认不编） |

顶层 CMake 选项：`CPP23P_BUILD_TESTS`（默认 ON）、`CPP23P_BUILD_DEMOS`（ON）、`CPP23P_WERROR`（ON）、`CPP23P_BUILD_MODULES`（OFF）、`CPP23P_SANITIZER`（`none`）、`CPP23P_USE_VCPKG`（OFF）、`CPP23P_USE_CATCH2`（OFF）。指定编译器：`cmake --preset ci-debug -DCMAKE_CXX_COMPILER=g++-14`。

---

## 3. 快速上手：从克隆到第一条输出

```bash
git clone <仓库地址> cpp23-patterns
cd cpp23-patterns

cmake --preset ci-debug                       # 配置：探针会输出 5 项特性结果
cmake --build --preset ci-debug               # 构建 46 个可执行目标（23 demo + 23 test）
ctest --preset ci-debug --output-on-failure   # 运行 23 个单元测试
./build/debug/patterns/creational/singleton/cpp23p_demo_singleton
```

**预期输出**：

- 配置阶段打印 `-- cpp23p probes: generator=1 flat_map=1 mdspan=1 expected=1 deducing_this=1`（数值随编译器而变）。
- `ctest` 结尾：`100% tests passed, 0 tests failed out of 23`。
- demo 输出 7 行，对应 6 个可编译变体 + 推荐入口：

```text
classic singleton same=yes mode=singleton
concepts singleton mode=concepts
crtp singleton value=crtp same=yes
ranges singleton mode tier
coroutine singleton items=2
value_semantics singleton mode=value
recommended concepts singleton mode=concepts
```

单独跑某个测试：`ctest --preset ci-debug -R singleton -V`；单独跑某个 demo 目标：`cmake --build --preset ci-debug --target cpp23p_demo_builder`。

**没有 Ninja 时的等价路径**（生成到 `build/local`）：

```bash
cmake -S . -B build/local -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build/local -j
ctest --test-dir build/local --output-on-failure
```

> 可执行文件在 `build/<preset 目录>/patterns/<group>/<pattern>/cpp23p_demo_<pattern>`，因为 demo/test 目标由各模式目录的 `CMakeLists.txt` 注册，不在 `demos/` 源码目录下。

**想验证全部实现单元**（可选，慢，约 5–8 分钟）：

```bash
python tools/verify.py           # 24 个合并 TU 语法检查 + 46 个 demo/test 构建运行
python tools/verify_modules.py   # 25 个命名模块接口编译（BMI）
```

结果写入 `docs/VERIFICATION_REPORT.md` 与 `docs/MODULE_VERIFICATION_REPORT.md`。

---

## 4. 目录结构导览

| 目录 / 文件 | 职责 |
|---|---|
| `compat/` | C++23 特性降级垫片（5 个头文件），最底层依赖 |
| `util/` | 通用 concepts、类型工具、零依赖 mini 测试框架 |
| `patterns/` | **主体**：`creational/`(5) / `structural/`(7) / `behavioral/`(11)，每模式一个目录 |
| `demos/` | 23 个 `*_demo.cpp`，一次跑完某模式的 6 个可编译实现 |
| `tests/unit/` | 23 个 `*_test.cpp`，逐个断言 13 条 |
| `modules/` | 2 个聚合命名模块接口（特性门控） |
| `cmake/` | 6 个 CMake 模块：警告、消毒器、探针、依赖、清单注册、模块支持 |
| `CMakeLists.txt` | 顶层入口：C++23、选项、`enable_testing()`、子目录顺序 |
| `CMakePresets.json` | configure/build/test 预设 |
| `tools/gen/` | manifest 驱动的仓库生成器（数据 + 模板），**产物的事实上游** |
| `tools/verify*.py` | 全量验证脚本与报告生成 |
| `docs/` | 规划、索引、指南、ADR、验证报告、`diagrams/`(mermaid+plantuml)、`figures/` |
| `.github/workflows/` | 5 条 CI：ci / sanitizers / coverage / clang-tidy / modules |
| `ARCHITECTURE.md` | 带逐项注释的完整工程结构图（file tree） |
| `code-readme.md` | 本文档 |

单模式目录（`patterns/<group>/<pattern>/`）结构固定：

```text
<pattern>/
├── manifest.json          # 元数据事实源
├── CMakeLists.txt         # INTERFACE 库 + demo/test 目标 + add_test()
├── README.md              # 内嵌 mermaid + plantuml 双图
├── diagram.mmd / diagram.puml
├── variants/              # 6 个转发头 + modules.cppm（模块接口真身）
└── include/cpp23p/patterns/<group>/<pattern>/
    ├── <pattern>.hpp      # 推荐入口
    └── variants/          # 6 个实现真身（header-only）
```

完整逐文件清单见 `ARCHITECTURE.md`，无注释版见 `docs/PROJECT_FILE_TREE.md`。

---

## 5. 核心模块解析（按依赖与调用顺序）

两条链值得分清：**构建时数据流** `tools/gen → manifest.json → cmake/ → 可执行目标`；**编译/运行时依赖链** `compat → util → patterns → demos/tests`，`modules` 是门控分支。

### 5.1 `compat/` — 特性垫片（最底层）

- **输入**：编译器的标准库能力（`__has_include` + `__cpp_lib_*` 宏）。
- **输出**：`cpp23p::compat` 下的统一别名 `expected<T,E>` / `generator<T>` / `flat_map` / `mdspan` / `print` / `println`。
- **关键实现**：`generator.hpp` 在缺少 `std::generator` 时自写 `promise_type` + `iterator` 的协程生成器；`expected.hpp` 用 `optional<T>` + 错误值模拟；`print.hpp` 回退到 `std::cout`。
- **设计意图**：变体代码只写 `cpp23p::compat::*`，新旧编译器共用同一份源码；原则是「不把部分支持当支持」。

### 5.2 `util/` — 通用约束与 mini 测试框架

- **输入**：无（仅标准库）。
- **输出**：`cpp23p::util` 的 `StringLike` / `HasRunDemo` / `InvocableReturningString`；`cpp23p/test.hpp` 的 `CPP23P_CHECK(expr)`、`contains()`、`summary()`。
- **设计意图**：本地与 CI 都不必联网拉测试框架；失败时打印 `CHECK FAILED: <表达式> @ <文件>:<行>`，`summary()` 返回非零退出码供 `ctest` 判定。

### 5.3 `cmake/` + 顶层 `CMakeLists.txt` — 构建骨架

- **输入**：`CMakePresets.json` 的选项、编译器身份、5 项特性探针结果。
- **输出**：46 个可执行目标、23 个 `add_test(NAME group.pattern)`、`CTestTestfile.cmake`。
- **关键函数**：`cpp23p_set_warnings()`（GCC/Clang `-Wall… -Werror`，MSVC `/W4 /WX`）、`cpp23p_set_sanitizer()`（`asan/ubsan/tsan/lsan`）、`cpp23p_register_pattern()`（校验 manifest 后 `add_subdirectory`）。
- **顺序要点**：`enable_testing()` 必须在 `add_subdirectory(patterns)` **之前**调用，否则子目录里的 `add_test` 不会写进 `CTestTestfile.cmake`；全局 `CMAKE_CXX_SCAN_FOR_MODULES=0`，只在模块目标开启扫描。

### 5.4 `patterns/<group>/<pattern>/` — 主体实现

- **输入**：`tools/gen/data_<group>.py` 里的 7 个代码片段 + `manifest.json` 元数据。
- **输出**：INTERFACE 库 `cpp23p::<pattern>`；6 个可编译变体头 + 1 个 `modules.cppm` + 推荐入口 + 转发头 + 双图 + README。
- **关键契约**：`demo()` 返回可判定字符串，`run_demo()` 转发到 `demo()`；命名空间 `cpp23p::patterns::<group>::<pattern>::variants::<variant>`；`static_assert` 散布在 concepts / 值语义变体中，**编译即测试**。
- **设计意图**：同一意图的 7 种写法共享接口，便于并排 diff；`manifest.json` 作为唯一事实源供 CMake 与文档索引读取。例如 `creational/singleton/variants/concepts.hpp` 定义 `SingletonLike` 约束与 `InstanceOf<T>`；`classic.hpp` 用私有构造 + 函数局部静态的 `Config::instance()`；`value_semantics.hpp` 用不可变 `ConfigSnapshot` + `expected` 表达「缺失键」。

### 5.5 `demos/` 与 `tests/` — 消费者

- **输入**：某模式的 6 个变体头 + 推荐入口头。
- **输出**：demo 打印 7 行；test 执行 13 条断言（6 变体 × 2 个关键字 + 推荐入口），成功时输出 `all checks passed`。
- **设计意图**：demo 供人观察每种写法的实际行为；test 防止片段退化为空壳；两者由模式目录的 `CMakeLists.txt` 一起注册，CI 的覆盖率/消毒器流水线复用同一批二进制。

### 5.6 `modules/` — 第 7 个实现（门控）

- **输入**：`modules.cppm`、`patterns.cppm`、23 个 `variants/modules.cppm`。
- **输出**：BMI（GCC 写到 `gcm.cache/`，已忽略）；`cpp23p` 顶层模块与 `:patterns` 分区。
- **设计意图**：`import std` 至今无跨编译器一致实现，故模块变体不进主干，默认 `CPP23P_BUILD_MODULES=OFF`；用 `cmake --preset ci-modules` 单独验证。

### 5.7 `tools/gen/` — 产物的上游（维护者视角）

- **输入**：`data_creational.py` / `data_structural.py` / `data_behavioral.py` 中的模式片段，以及 `variant_templates.py` / `doc_templates.py` / `project_templates.py`。
- **输出**：幂等重写 553 个文件（含全部实现、demo、测试、CMake、CI、文档），清单记录在 `tools/gen/generated_files.json`。
- **关键命令**：`python tools/gen/gen_all.py`。**不要直接手改生成物**，改数据文件后重跑（内容不变时不会扰动文件 mtime）。

### 5.8 `docs/`、`ADR/`、`.github/` — 说明与保障

`docs/` 含规划、模式索引、变体取舍指南、构建/CI/测试指南与实测报告；`ADR/` 记录 5 条架构决策（工具链基线、模块可选、探针策略、全量矩阵、双图文档）；CI 5 条流水线覆盖三平台 × 编译器矩阵、消毒器、覆盖率、静态分析与模块门控。

---

## 6. 调试与分析指南

### 6.1 断点调试

```bash
cmake --preset ci-debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON   # 生成 compile_commands.json
gdb ./build/debug/patterns/creational/singleton/cpp23p_demo_singleton
(gdb) break main
(gdb) break 'cpp23p::patterns::creational::singleton::variants::classic::demo()'
(gdb) run
(gdb) bt
```

- Debug 预设带 `-g`；实现全是 header-only 的 `inline` 函数，用**全限定名**下断点即可，无需链接库符号。
- VS Code / CLion / Vim+clangd 可直接打开 `compile_commands.json`（该文件被 `.gitignore` 忽略）获得跳转与补全；Windows 用 VS 调试器打开同目录可执行文件。

### 6.2 日志与失败定位

项目没有日志框架，输出只有三类：demo 的 `cpp23p::compat::println`、测试的 `CHECK FAILED: ... @ 文件:行`、CMake 的探针行 `cpp23p probes: ...`。定位顺序建议：

```bash
ctest --preset ci-debug -R <pattern> --output-on-failure   # 单个测试
ctest --test-dir build/debug -V                            # 看完整命令行与输出
./build/debug/patterns/<group>/<pattern>/cpp23p_demo_<pattern>   # 直接看 7 行输出
```

### 6.3 推荐工具与技巧

| 目的 | 做法 |
|---|---|
| 静态检查 | `clang-tidy -p build/debug <源文件>`（规则在 `.clang-tidy`）；格式化用 `.clang-format` |
| 内存/未定义行为 | `cmake --preset ci-asan && cmake --build --preset ci-asan`（`CPP23P_SANITIZER=asan`，已接入每个目标）；也可 `ubsan` / `tsan` / `lsan` |
| API 文档 | `doxygen docs/Doxyfile`，从头文件注释生成 |
| 全量覆盖 | `USE_PCH=1 python tools/verify.py`（PCH 仅加速解析）；24 个合并 TU 一次包含 7 个实现，能查出符号冲突 |
| 自定义工具链 | 验证脚本支持 `CXX` / `STD` / `EXTRA_FLAGS` / `PATCH_EXE` 环境变量注入 |
| 读结构 | `diagram.puml` 看经典类图、`diagram.mmd` 看机制与变体映射；全局图在 `docs/diagrams/` |
| 定位生成来源 | 对 `patterns/**` 里任何一行有疑问，去 `tools/gen/data_<group>.py` 搜对应片段 |

**阅读单个模式的推荐顺序**：`manifest.json`（意图/角色）→ `<pattern>.hpp`（推荐哪个变体）→ `variants/classic.hpp`（OOP 基线）→ 任一现代变体 → `demos/.../*_demo.cpp`（观察行为）→ `tests/.../*_test.cpp`（判定标准）→ `README.md` 里的双图。

---

## 7. 使用示例

以下三例均已用 GCC 16.2 `-std=c++23` 实测。因为库是 header-only，手动编译只需把三段 include 路径传给编译器；在 CMake 工程里更简单，链接 `cpp23p::<pattern>` 即自动带上这些路径。

### 示例 A：调用推荐入口（最短路径）

```bash
cat > /tmp/hello.cpp <<'EOF'
#include <cpp23p/patterns/creational/singleton.hpp>
#include <cpp23p/compat/print.hpp>

int main() {
  cpp23p::compat::println(cpp23p::patterns::creational::singleton::run_demo());
}
EOF
g++ -std=c++23 \
  -Icompat/include -Iutil/include -Ipatterns/creational/singleton/include \
  /tmp/hello.cpp -o /tmp/hello
/tmp/hello
```

预期输出：`concepts singleton mode=concepts`

1. `<pattern>.hpp` 是推荐入口，内部只 `#include` 该模式 `concepts` 变体的实现真身，并暴露 `run_demo()`。
2. `cpp23p::compat::println` 是 `std::print` 的降级替代，避免依赖尚未普及的标准库实现。
3. 三个 `-I` 分别对应 `compat/`、`util/`、该模式的 `include/`；用 CMake 的 `cpp23p::singleton` 目标时无需手写。

### 示例 B：并排对照变体，并用 concept 约束自己的类型

```bash
cat > /tmp/compare.cpp <<'EOF'
#include <cpp23p/patterns/creational/singleton/variants/classic.hpp>
#include <cpp23p/patterns/creational/singleton/variants/concepts.hpp>
#include <cpp23p/patterns/creational/singleton/variants/value_semantics.hpp>
#include <cpp23p/compat/print.hpp>
#include <map>
#include <string>
#include <string_view>
#include <utility>

namespace co = cpp23p::patterns::creational::singleton::variants::concepts;

struct MyRegistry {
  std::map<std::string, std::string> m;
  void set(std::string k, std::string v) { m[std::move(k)] = std::move(v); }
  std::string get(std::string_view k) const {
    return m.contains(std::string(k)) ? m.at(std::string(k)) : "?";
  }
};
static_assert(co::SingletonLike<MyRegistry>);

int main() {
  auto& reg = co::InstanceOf<MyRegistry>::get();
  reg.set("tier", "23");
  cpp23p::compat::println("my registry tier=" + reg.get("tier"));
  cpp23p::compat::println(
      cpp23p::patterns::creational::singleton::variants::classic::run_demo());
  cpp23p::compat::println(
      cpp23p::patterns::creational::singleton::variants::value_semantics::run_demo());
}
EOF
g++ -std=c++23 \
  -Icompat/include -Iutil/include -Ipatterns/creational/singleton/include \
  /tmp/compare.cpp -o /tmp/compare
/tmp/compare
```

预期输出：

```text
my registry tier=23
classic singleton same=yes mode=singleton
value_semantics singleton mode=value
```

1. 三个 `#include` 分别取 OOP 基线、concepts 变体、值语义变体，命名空间彼此隔离，可放进同一翻译单元（验证脚本的合并 TU 正是这么做的）。
2. `SingletonLike` 要求 `set(std::string, std::string) -> void` 与 `get(std::string_view)` 返回可转 `std::string` 的值；`static_assert` 在编译期检查自定义类型。
3. `InstanceOf<T>::get()` 是 concepts 变体提供的函数局部静态单例，`MyRegistry` 不需要继承任何基类。
4. 对照 `classic`（`Config::instance()` 私有构造）与 `value_semantics`（不可变快照 + `expected`），能直观看出同一意图的三种状态管理策略。

### 示例 C：写自己的测试，并使用垫片与协程

```bash
cat > /tmp/my_test.cpp <<'EOF'
#include <cpp23p/test.hpp>
#include <cpp23p/compat/expected.hpp>
#include <cpp23p/compat/generator.hpp>
#include <cpp23p/patterns/creational/singleton.hpp>
#include <string>

cpp23p::compat::expected<std::string, std::string> lookup(const std::string& key) {
  if (key != "mode") return cpp23p::compat::unexpected<std::string>("unknown key");
  return std::string("concepts");
}
cpp23p::compat::generator<int> ticks() { co_yield 1; co_yield 2; }

int main() {
  auto v = lookup("mode");
  CPP23P_CHECK(v.has_value());
  CPP23P_CHECK(*v == "concepts");
  CPP23P_CHECK(!lookup("other").has_value());
  int sum = 0;
  for (int x : ticks()) sum += x;
  CPP23P_CHECK(sum == 3);
  CPP23P_CHECK(cpp23p::test::contains(
      cpp23p::patterns::creational::singleton::run_demo(), "singleton"));
  return cpp23p::test::summary();
}
EOF
g++ -std=c++23 \
  -Icompat/include -Iutil/include -Ipatterns/creational/singleton/include \
  /tmp/my_test.cpp -o /tmp/my_test
/tmp/my_test
```

预期输出：`all checks passed`（退出码 0）

1. `CPP23P_CHECK` 失败时打印表达式与文件行号；`summary()` 把失败数转成进程退出码，`ctest` 据此判定。
2. `compat::expected` 与 `compat::generator` 让代码在有无完整 C++23 标准库的编译器上写法一致。
3. 最后一条断言复用第 1 节的「输出含模式关键字」契约，示范如何给新实现补测试。

### 示例 D：接入自己的 CMake 目标

```cmake
# 在已包含本仓库的构建里
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE cpp23p::singleton)
```

`cpp23p::singleton` 是 INTERFACE 库，自动传递 `util/` 与 `compat/` 的 include 路径。若要试第 7 个实现（命名模块），用 `cmake --preset ci-modules && cmake --build --preset ci-modules`，并在源码里 `import cpp23p.patterns.creational.singleton;`——注意它默认关闭，且要求 CMake 3.28+ / Ninja / GCC 14+ 或 MSVC 14.52+。

---

## 8. 常见问题与排查

**1. `cmake --preset ci-debug` 报 "Could not read presets" 或找不到 Ninja**
预设要求 CMake ≥ 3.28 且生成器为 Ninja。安装 `ninja-build`，或改用第 3 节「没有 Ninja」的 `Unix Makefiles` 命令。

**2. `CMake 3.2x is less than required 3.28` / VS2026 生成器不识别**
升级 CMake；`Visual Studio 18 2026` 生成器在 CMake 4.2 才加入，主矩阵因此统一用 Ninja。

**3. `error: unrecognized command-line option '-std=c++23'` 或 `std::expected` 相关报错**
编译器低于基线：GCC < 14、Clang < 19、MSVC 生成工具 < 14.52。注意 VS 2026 的 18.x 是 VS 版本，工具集是 14.5x；14.52 才提供 `/std:c++23`。

**4. `fatal error: cpp23p/compat/expected.hpp: No such file or directory`**
手写 `g++` 时漏了 `-Icompat/include`（模式实现真身统一包含 5 个垫片头）。用 CMake 目标 `cpp23p::<pattern>` 则自动带上，无需手工加。

**5. `-Werror` 把旧风格转换、聚合初始化缺字段、变量遮蔽变成错误**
这是 `CPP23P_WERROR=ON` 的预期行为，按提示修代码；临时排查可用 `-DCPP23P_WERROR=OFF`，但不要带此设置提交。

**6. `ctest` 显示 `No tests were found!!!`**
需要 `CPP23P_BUILD_TESTS=ON`（默认 ON），且顶层 `enable_testing()` 在 `add_subdirectory(patterns)` 之前；检查 `build/debug/CTestTestfile.cmake` 是否含 `add_test`。

**7. `./build/debug/demos/.../builder_demo: No such file or directory`**
可执行文件在 `build/debug/patterns/<group>/<pattern>/cpp23p_demo_<pattern>`；`demos/` 只放源码。可用 `cmake --build --preset ci-debug --target cpp23p_demo_builder` 单独构建。

**8. 命名模块变体编译失败 / `import std` 报错**
模块变体默认关闭（`CPP23P_BUILD_MODULES=OFF`），且 `import std` 无跨编译器一致实现；用 `ci-modules` 预设与满足门槛的工具链单独验证。GCC 的 BMI 缓存 `gcm.cache/` 已被忽略，不属于源码。

**9. 改了 `patterns/**` 里的文件，重跑生成器后改动消失**
这些文件由 `tools/gen/gen_all.py` 幂等生成。改 `tools/gen/data_<group>.py` 中对应片段或模板，再重跑生成器，最后 `python tools/verify.py`。

**10. `-DCPP23P_USE_CATCH2=ON` 在离线环境卡住或失败**
该选项通过 FetchContent 拉取 Catch2 v3，需要网络；默认 OFF 使用仓库自带的 `cpp23p/test.hpp`。

**11. `python tools/verify.py` 用错标准开关**
脚本默认 `STD=-std=c++2b`（兼容旧编译器），可显式 `STD=-std=c++23`；`EXTRA_FLAGS` 注入 sysroot 等，`USE_PCH=1` 提速，`PATCH_EXE` 处理非系统 glibc 的产物。

**12. 中文文档/路径乱码、换行符异常**
`.gitattributes` 规定 UTF-8 无 BOM + LF；`.clang-format` 为 LLVM 基础、2 空格、列宽 100。

**13. 本地全绿但 CI 挂**
CI 覆盖三平台 × 编译器矩阵、消毒器、覆盖率、clang-tidy、模块门控，比本地单条路径严格；先看 `.github/workflows/` 对应流水线日志，再用相同 preset 复现。

**延伸阅读**：`docs/BUILD_GUIDE.md`（工具链）、`docs/TEST_STRATEGY.md`（测试）、`docs/VARIANT_DECISION_GUIDE.md`（7 变体怎么选）、`docs/COMPAT_SHIMS.md`（垫片）、`docs/MODULES_GUIDE.md`（模块）、`ADR/README.md`（决策背景）、`docs/UBUNTU_GCC16_VALIDATION.md`（GCC 16.2 实测结果）。

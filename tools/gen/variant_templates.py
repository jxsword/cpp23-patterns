# -*- coding: utf-8 -*-
"""7 类实现单元的代码模板：classic / concepts / crtp / ranges / modules / coroutine / value_semantics。"""

VARIANTS = ["classic", "concepts", "crtp", "ranges", "modules", "coroutine", "value_semantics"]
BUILDABLE = [v for v in VARIANTS if v != "modules"]  # 命名模块由特性门控单独编译

INCLUDES = r'''#include <algorithm>
#include <cctype>
#include <concepts>
#include <coroutine>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <ranges>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
#include <cpp23p/compat/expected.hpp>
#include <cpp23p/compat/generator.hpp>
#include <cpp23p/compat/flat_map.hpp>
#include <cpp23p/compat/mdspan.hpp>
#include <cpp23p/compat/print.hpp>
#include <cpp23p/util/concepts.hpp>
'''

VARIANT_LABEL = {
    "classic": "传统 OOP 基线（虚函数 / 继承 / 多态）",
    "concepts": "C++20 concepts 约束 + 编译期 static_assert",
    "crtp": "CRTP 静态多态（零虚函数开销）",
    "ranges": "ranges / views 函数式管线",
    "modules": "C++20/23 命名模块分区（特性门控）",
    "coroutine": "coroutines / generator 惰性序列",
    "value_semantics": "值语义 + variant / expected 错误通道",
}

NS = lambda pat: f"cpp23p::patterns::{pat['group']}::{pat['id']}"
INC = lambda pat, v: f"cpp23p/patterns/{pat['group']}/{pat['id']}/variants/{v}.hpp"


def variant_header(pat, variant, fragment):
    """生成 variants/<variant>.hpp（classic 也在同一目录，命名空间 ...::variants::classic）。"""
    banner = (f"// {pat['name']} — {VARIANT_LABEL[variant]}\n"
              f"// 模式意图: {pat['intent']}\n"
              f"// 编译单元: {pat['group']}/{pat['id']}/variants/{variant}\n"
              f"// 生成自 tools/gen；契约: 命名空间内须提供 inline std::string demo()\n")
    need_coroutine = "#include <coroutine>\n" if variant == "coroutine" else ""
    return (f"#pragma once\n" + banner + INCLUDES + need_coroutine +
            f"\nnamespace {NS(pat)}::variants::{variant} {{\n"
            f"{fragment.strip()}\n\n"
            f"inline std::string run_demo() {{ return demo(); }}\n"
            f"}}  // namespace {NS(pat)}::variants::{variant}\n")


def module_interface(pat, fragment):
    """生成 variants/modules.cppm；命名模块需全局模块片段承载 #include。"""
    return (f"module;\n" + INCLUDES +
            f"\nexport module cpp23p.patterns.{pat['group']}.{pat['id']};\n\n"
            f"export namespace {NS(pat)}::variants::modules {{\n"
            f"{fragment.strip()}\n\n"
            f"inline std::string run_demo() {{ return demo(); }}\n"
            f"}}  // namespace\n")


def recommended_header(pat):
    rec = pat["recs"][0] if pat["recs"] else "classic"
    return (f"#pragma once\n"
            f"// 推荐实现入口: {pat['name']} → {rec} 变体\n"
            f"#include <{INC(pat, rec)}>\n\n"
            f"namespace {NS(pat)} {{\n"
            f"inline std::string run_demo() {{ return variants::{rec}::run_demo(); }}\n"
            f"}}  // namespace {NS(pat)}\n")


def demo_cpp(pat):
    lines = [f"// {pat['name']} demo: 依次运行该模式的全部 6 个可编译实现单元",
             f"// 第 7 个实现（modules 命名模块）由 CPP23P_BUILD_MODULES 门控的 target 覆盖",
             "#include <cpp23p/compat/print.hpp>"]
    for v in BUILDABLE:
        lines.append(f"#include <{INC(pat, v)}>")
    lines.append(f"#include <cpp23p/patterns/{pat['group']}/{pat['id']}.hpp>")
    lines += ["", "int main() {"]
    for v in BUILDABLE:
        lines.append(f"  cpp23p::compat::println({NS(pat)}::variants::{v}::run_demo());")
    lines.append(f"  cpp23p::compat::println(\"recommended \" + {NS(pat)}::run_demo());")
    lines.append("  return 0;")
    lines.append("}")
    return "\n".join(lines) + "\n"


def test_cpp(pat):
    lines = [f"// {pat['name']} 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口",
             "#include <cpp23p/test.hpp>"]
    for v in BUILDABLE:
        lines.append(f"#include <{INC(pat, v)}>")
    lines.append(f"#include <cpp23p/patterns/{pat['group']}/{pat['id']}.hpp>")
    lines += ["", "int main() {", "  using cpp23p::test::contains;"]
    for v in BUILDABLE:
        lines.append(f"  CPP23P_CHECK(contains({NS(pat)}::variants::{v}::run_demo(), \"{v}\"));")
        lines.append(f"  CPP23P_CHECK(contains({NS(pat)}::variants::{v}::run_demo(), \"{pat['expect']}\"));")
    lines.append(f"  CPP23P_CHECK(contains({NS(pat)}::run_demo(), \"{pat['expect']}\"));")
    lines.append("  return cpp23p::test::summary();")
    lines.append("}")
    return "\n".join(lines) + "\n"


def manifest_json(pat):
    import json
    impl = []
    for v in VARIANTS:
        impl.append({
            "variant": v,
            "file": f"variants/{v}.cppm" if v == "modules" else f"variants/{v}.hpp",
            "impl_file": (f"variants/{v}.cppm" if v == "modules"
                          else f"include/cpp23p/patterns/{pat['group']}/{pat['id']}/variants/{v}.hpp"),
            "label": VARIANT_LABEL[v],
            "recommended": v in pat["recs"],
            "build": "gated" if v == "modules" else "header-only",
            "namespace": f"{NS(pat)}::variants::{v}",
        })
    return json.dumps({
        "id": pat["id"], "name": pat["name"], "group": pat["group"],
        "intent": pat["intent"], "topic": pat["topic"],
        "applicable_when": pat["when"], "avoid_when": pat["avoid"],
        "participants": pat["roles"], "expect": pat["expect"],
        "implementations": impl,
        "diagrams": {"plantuml": "diagram.puml", "mermaid": "diagram.mmd"},
    }, ensure_ascii=False, indent=2) + "\n"


def pattern_readme(pat):
    rows = []
    for v in VARIANTS:
        mark = "★ 推荐" if v in pat["recs"] else "○ 全量补齐（矩阵标 –，牵强但可行）"
        rows.append(f"| `{v}` | {VARIANT_LABEL[v]} | {mark} | `variants/{v}.{'cppm' if v == 'modules' else 'hpp'}` |")
    return f"""# {pat['name']}（{pat['group']}）

> {pat['intent']}

## 意图与适用性

- **应用场景**：{'；'.join(pat['when'])}
- **不适用**：{'；'.join(pat['avoid'])}
- **示例领域**：{pat['topic']}
- **GoF 参与者**：{', '.join(pat['roles'])}

## 全部实现单元（7/7）

本模式目录提供 **classic 基线 + 6 类现代 C++23 变体**，共 7 个实现单元；其中 `modules` 为命名模块（由 `CPP23P_BUILD_MODULES` 门控编译），其余 6 个均为可独立编译的 header-only 单元，每个都提供 `run_demo()`。

| 变体 | 实现机制 | 矩阵标记 | 文件 |
|---|---|---|---|
{chr(10).join(rows)}

> 规划文档的「23 模式 × 6 变体覆盖矩阵」标 – 的组合，此处仍给出最小可行实现，保证「每种模式的所有实现」完整落地；取舍见 `docs/VARIANT_DECISION_GUIDE.md`。
>
> `variants/<variant>.hpp` 是规划约定路径的转发头，实现真身位于 `include/cpp23p/patterns/{pat['group']}/{pat['id']}/variants/<variant>.hpp`（可安装、可被 `<...>` 包含）；`modules.cppm` 为模块接口真身。

## PlantUML 类图

```plantuml
{pat.get('_puml', '').strip()}
```

（独立文件：`diagram.puml`）

## Mermaid 流程图

```mermaid
{pat.get('_mmd', '').strip()}
```

（独立文件：`diagram.mmd`）

## 编译与运行

```bash
cmake --preset ci-debug && cmake --build --preset ci-debug --target cpp23p_demo_{pat['id']}
./build/debug/patterns/{pat['group']}/{pat['id']}/cpp23p_demo_{pat['id']}
ctest --preset ci-debug -R {pat['id']}
```

## 取舍速查

- `classic`：运行时多态、易扩展新产品/状态，代价是虚调用与堆分配。
- `concepts` + `crtp`：编译期约束与静态多态，零虚调用，代价是模板实例化与错误信息长度。
- `ranges` / `coroutine`：声明式与惰性，适合流水线与遍历，代价是可读性门槛与生命周期注意事项。
- `value_semantics`：`variant` + `expected` 把分支与错误编码进类型，编译期穷尽检查，代价是 `visit` 样板。
- `modules`：更快的编译与显式导出面，代价是工具链门槛（CMake 3.28+ / Ninja / VS2026 生成器需 4.2+）。
"""


def pattern_cmake(pat):
    """每模式一个 INTERFACE 库 + demo + test 的注册片段。"""
    return f"""# 自动注册: {pat['name']} ({pat['group']})
add_library(cpp23p_{pat['id']} INTERFACE)
add_library(cpp23p::{pat['id']} ALIAS cpp23p_{pat['id']})
target_include_directories(cpp23p_{pat['id']} INTERFACE
  $<BUILD_INTERFACE:${{CMAKE_CURRENT_SOURCE_DIR}}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_{pat['id']} INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_{pat['id']}
    ${{CMAKE_SOURCE_DIR}}/demos/{pat['group']}/{pat['id']}_demo.cpp)
  target_link_libraries(cpp23p_demo_{pat['id']} PRIVATE cpp23p_{pat['id']})
  cpp23p_set_warnings(cpp23p_demo_{pat['id']})
  cpp23p_set_sanitizer(cpp23p_demo_{pat['id']})
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_{pat['id']}
    ${{CMAKE_SOURCE_DIR}}/tests/unit/{pat['group']}/{pat['id']}_test.cpp)
  target_link_libraries(cpp23p_test_{pat['id']} PRIVATE cpp23p_{pat['id']})
  cpp23p_set_warnings(cpp23p_test_{pat['id']})
  cpp23p_set_sanitizer(cpp23p_test_{pat['id']})
  add_test(NAME {pat['group']}.{pat['id']} COMMAND cpp23p_test_{pat['id']})
endif()
"""


def plantuml_diagram(pat):
    roles = pat["roles"]
    cls = []
    for i, r in enumerate(roles):
        nm = r.split("(")[0].strip().replace("/", "_").replace(" ", "")
        cls.append(f'class "{r}" as C{i} {{\n  +{pat["id"]}_operation()\n}}')
    edges = "\n".join(f"C{i} ..> C{i+1} : collaborates" for i in range(len(roles) - 1))
    return f"""@startuml {pat['id']}_class
' {pat['name']} — GoF {pat['group']} 模式经典结构
' 意图: {pat['intent']}
skinparam classAttributeIconSize 0
title {pat['name']} ({pat['group']}) — classic 基线类图

{chr(10).join(cls)}
{edges}

note right of C0
  现代变体: concepts / crtp / ranges
  modules / coroutine / value_semantics
end note
@enduml
"""


def mermaid_diagram(pat):
    nodes = []
    for i, r in enumerate(roles := pat["roles"]):
        label = r.replace("/", " / ").replace("(", " (").replace(")", ")")
        nodes.append(f'    R{i}["{label}"]')
    edges = "\n".join(f"    R{i} --> R{i+1}" for i in range(len(roles) - 1))
    variants = "\n".join(f"    M --> V{i}['{v}']" for i, v in enumerate(VARIANTS))
    return f"""flowchart LR
%% {pat['name']} — {pat['group']} 模式流程与变体映射
    Client["Client / demo"] --> M["{pat['name']} 机制"]
{chr(10).join(nodes)}
    M --> R0
{edges}
    M --> Impl["全部 7 实现单元"]
{variants}
    Impl --> Out["run_demo() 输出"]
"""

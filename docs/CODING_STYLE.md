# 编码规范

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

# 兼容层垫片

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

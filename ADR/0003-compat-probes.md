# ADR 0003 特性探测与垫片

- 状态：已接受
- 决策：`cmake/FeatureProbe.cmake` 用 `check_cxx_source_compiles` 实测；`compat/` 提供 5 个统一别名头。
- 依据：cppreference 多条标注"部分/实验"，且已知 Clang 实现 deducing this 却未定义 `__cpp_explicit_this_parameter`。
- 后果：变体代码零条件编译即可跨编译器；"部分支持"一律降级。

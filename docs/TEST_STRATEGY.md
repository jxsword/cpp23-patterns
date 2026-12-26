# 测试策略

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

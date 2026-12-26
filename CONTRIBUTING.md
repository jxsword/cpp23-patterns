# 贡献指南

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

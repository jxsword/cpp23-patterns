# ADR 0002 命名模块为可选变体

- 状态：已接受
- 决策：`CPP23P_BUILD_MODULES=OFF` 默认；23 个 `modules.cppm` 作为每模式第 7 个实现，由特性门控单独构建。
- 依据：`import std` 无跨编译器一致实现；CMake 3.28 才让 CXX_MODULES 脱离实验态；全局模块扫描会拖慢构建。
- 后果：主干保持头文件 + include；模块变体用于对照与前瞻验证，CI 单独一条 `modules.yml`。

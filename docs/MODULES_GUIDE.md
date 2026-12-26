# 命名模块变体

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

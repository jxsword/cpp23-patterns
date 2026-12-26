```text
cpp23-patterns/  # C++23 设计模式全覆盖项目根目录
├── .github/  # GitHub Actions 工作流
│   └── workflows/  # 5 条 CI 流水线定义
│       ├── ci.yml  # 主 CI：三平台 × 三编译器 × Debug/Release 矩阵
│       ├── clang-tidy.yml  # 静态分析流水线
│       ├── coverage.yml  # 覆盖率采集与上报
│       ├── modules.yml  # 命名模块变体门控构建
│       └── sanitizers.yml  # asan/ubsan/tsan 消毒器流水线
├── ADR/  # 架构决策记录（ADR）
│   ├── 0001-toolchain-baseline.md  # ADR 0001 工具链基线
│   ├── 0002-modules-optional.md  # ADR 0002 命名模块为可选变体
│   ├── 0003-compat-probes.md  # ADR 0003 特性探测与垫片
│   ├── 0004-full-implementation-matrix.md  # ADR 0004 23 × 7 全量实现
│   ├── 0005-dual-diagram-docs.md  # ADR 0005 mermaid + plantuml 双图描述
│   └── README.md  # ADR 索引与撰写约定
├── bench/  # 性能基准占位与说明
│   └── README.md  # 基准测试规划与后续接入说明
├── cmake/  # 可复用 CMake 模块（探针/警告/清单）
│   ├── Deps.cmake  # 第三方依赖获取（vcpkg / find_package）
│   ├── FeatureProbe.cmake  # check_cxx_source_compiles 实测 C++23 特性开关
│   ├── ModulesSupport.cmake  # 命名模块 FILE_SET CXX_MODULES 支持与门控
│   ├── PatternManifest.cmake  # 读取 manifest.json 批量注册模式目标
│   ├── Sanitizers.cmake  # asan / ubsan / tsan / lsan 开关
│   └── Warnings.cmake  # 跨编译器警告集与 -Werror 开关
├── compat/  # C++23 特性降级垫片（INTERFACE 库）
│   ├── include/  # 垫片头文件根
│   │   └── cpp23p/  # cpp23p 命名空间根
│   │       └── compat/  # 5 个 C++23 特性垫片
│   │           ├── expected.hpp  # std::expected 降级垫片
│   │           ├── flat_map.hpp  # std::flat_map 降级垫片
│   │           ├── generator.hpp  # std::generator 降级垫片（coroutine）
│   │           ├── mdspan.hpp  # std::mdspan 降级垫片
│   │           └── print.hpp  # std::print 降级垫片
│   └── CMakeLists.txt  # cpp23p::compat INTERFACE 库定义
├── demos/  # 23 个模式的可运行演示源码
│   ├── behavioral/  # 行为型组 11 个模式的演示
│   │   ├── chain_of_responsibility_demo.cpp  # chain of responsibility 模式 7 变体可运行演示
│   │   ├── command_demo.cpp  # command 模式 7 变体可运行演示
│   │   ├── interpreter_demo.cpp  # interpreter 模式 7 变体可运行演示
│   │   ├── iterator_demo.cpp  # iterator 模式 7 变体可运行演示
│   │   ├── mediator_demo.cpp  # mediator 模式 7 变体可运行演示
│   │   ├── memento_demo.cpp  # memento 模式 7 变体可运行演示
│   │   ├── observer_demo.cpp  # observer 模式 7 变体可运行演示
│   │   ├── state_demo.cpp  # state 模式 7 变体可运行演示
│   │   ├── strategy_demo.cpp  # strategy 模式 7 变体可运行演示
│   │   ├── template_method_demo.cpp  # template method 模式 7 变体可运行演示
│   │   └── visitor_demo.cpp  # visitor 模式 7 变体可运行演示
│   ├── creational/  # 创建型组 5 个模式的演示
│   │   ├── abstract_factory_demo.cpp  # abstract factory 模式 7 变体可运行演示
│   │   ├── builder_demo.cpp  # builder 模式 7 变体可运行演示
│   │   ├── factory_method_demo.cpp  # factory method 模式 7 变体可运行演示
│   │   ├── prototype_demo.cpp  # prototype 模式 7 变体可运行演示
│   │   └── singleton_demo.cpp  # singleton 模式 7 变体可运行演示
│   ├── structural/  # 结构型组 7 个模式的演示
│   │   ├── adapter_demo.cpp  # adapter 模式 7 变体可运行演示
│   │   ├── bridge_demo.cpp  # bridge 模式 7 变体可运行演示
│   │   ├── composite_demo.cpp  # composite 模式 7 变体可运行演示
│   │   ├── decorator_demo.cpp  # decorator 模式 7 变体可运行演示
│   │   ├── facade_demo.cpp  # facade 模式 7 变体可运行演示
│   │   ├── flyweight_demo.cpp  # flyweight 模式 7 变体可运行演示
│   │   └── proxy_demo.cpp  # proxy 模式 7 变体可运行演示
│   └── CMakeLists.txt  # 占位说明：demo 目标由各模式目录注册
├── docs/  # 全部文档、图与验证报告
│   ├── diagrams/  # 全局 mermaid / plantuml 图
│   │   ├── README.md  # 图目录说明与渲染方式
│   │   ├── architecture.mmd  # 整体架构图（mermaid）
│   │   ├── architecture.puml  # 整体架构图（plantuml）
│   │   ├── build_flow.mmd  # 构建流程图
│   │   ├── ci_pipeline.mmd  # CI 流水线图
│   │   ├── groups.puml  # 三组模式分类图
│   │   ├── layered.mmd  # 分层架构图
│   │   ├── modules_deps.puml  # 模块依赖关系图
│   │   ├── roadmap.mmd  # 阶段路线图
│   │   ├── sequence_dispatch.puml  # 调用时序图
│   │   ├── state_transitions.mmd  # 状态迁移图
│   │   └── variant_matrix.mmd  # 变体覆盖矩阵图
│   ├── figures/  # 规划文档配图（PNG）
│   │   ├── fig_feature_baseline.png  # C++23 特性门槛与 MSVC 14.5x 版本谱系图
│   │   └── fig_pattern_variant_matrix.png  # 23 模式 × 6 类现代变体覆盖矩阵图
│   ├── BUILD_GUIDE.md  # 构建指南
│   ├── CI_GUIDE.md  # CI 策略
│   ├── CODING_STYLE.md  # 编码规范
│   ├── COMPAT_SHIMS.md  # 兼容层垫片
│   ├── Cpp23设计模式全覆盖项目规划.md  # C++23 设计模式全覆盖项目规划（GoF 23 模式现代实现）
│   ├── Doxyfile  # Doxygen 配置：从头文件注释生成 API 文档
│   ├── IMPLEMENTATION_MATRIX.md  # 全量实现清单（23 × 7 = 161）
│   ├── MODULES_GUIDE.md  # 命名模块变体
│   ├── MODULE_VERIFICATION_REPORT.md  # 命名模块变体编译验证报告
│   ├── PROJECT_FILE_TREE.md  # 项目完整目录结构
│   ├── TEST_STRATEGY.md  # 测试策略
│   ├── UBUNTU_GCC16_VALIDATION.md  # Ubuntu / GCC 16.2 实测验证汇总
│   ├── VARIANT_DECISION_GUIDE.md  # 变体取舍指南（7 个实现怎么选）
│   ├── VERIFICATION_REPORT.md  # 全量验证报告
│   └── patterns_index.md  # 模式索引（manifest 驱动）
├── modules/  # 聚合命名模块接口（cpp23p / patterns）
│   ├── CMakeLists.txt  # cpp23p_modules 目标与 FILE_SET CXX_MODULES 配置
│   ├── cpp23p.cppm  # 顶层聚合模块（导出分区 cpp23p:patterns）
│   └── patterns.cppm  # 模块分区：聚合导出 23 个模式入口
├── patterns/  # 核心：GoF 23 模式 × 7 实现单元
│   ├── behavioral/  # 行为型模式组（11 种）
│   │   ├── chain_of_responsibility/  # 责任链模式（请求审批链）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── chain_of_responsibility/  # 责任链公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── chain_of_responsibility.hpp  # Chain of Responsibility 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.chain_of_responsibility
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Chain of Responsibility 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 责任链模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Chain of Responsibility 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Chain of Responsibility 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Chain of Responsibility 元数据：意图、角色、7 变体与推荐入口
│   │   ├── command/  # 命令模式（文本编辑器命令）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── command/  # 命令公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── command.hpp  # Command 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.command
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Command 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 命令模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Command 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Command 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Command 元数据：意图、角色、7 变体与推荐入口
│   │   ├── interpreter/  # 解释器模式（算术表达式求值）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── interpreter/  # 解释器公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── interpreter.hpp  # Interpreter 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.interpreter
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Interpreter 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 解释器模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Interpreter 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Interpreter 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Interpreter 元数据：意图、角色、7 变体与推荐入口
│   │   ├── iterator/  # 迭代器模式（自定义集合遍历）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── iterator/  # 迭代器公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── iterator.hpp  # Iterator 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.iterator
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Iterator 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 迭代器模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Iterator 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Iterator 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Iterator 元数据：意图、角色、7 变体与推荐入口
│   │   ├── mediator/  # 中介者模式（聊天室消息中转）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── mediator/  # 中介者公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── mediator.hpp  # Mediator 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.mediator
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Mediator 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 中介者模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Mediator 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Mediator 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Mediator 元数据：意图、角色、7 变体与推荐入口
│   │   ├── memento/  # 备忘录模式（编辑器快照）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── memento/  # 备忘录公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── memento.hpp  # Memento 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.memento
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Memento 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 备忘录模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Memento 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Memento 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Memento 元数据：意图、角色、7 变体与推荐入口
│   │   ├── observer/  # 观察者模式（温度传感订阅）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── observer/  # 观察者公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── observer.hpp  # Observer 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.observer
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Observer 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 观察者模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Observer 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Observer 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Observer 元数据：意图、角色、7 变体与推荐入口
│   │   ├── state/  # 状态模式（订单状态流转）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── state/  # 状态公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── state.hpp  # State 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.state
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 State 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 状态模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # State 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # State 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # State 元数据：意图、角色、7 变体与推荐入口
│   │   ├── strategy/  # 策略模式（排序/压缩策略）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── strategy/  # 策略公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── strategy.hpp  # Strategy 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.strategy
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Strategy 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 策略模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Strategy 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Strategy 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Strategy 元数据：意图、角色、7 变体与推荐入口
│   │   ├── template_method/  # 模板方法模式（数据导入流水线）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── template_method/  # 模板方法公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── template_method.hpp  # Template Method 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.template_method
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Template Method 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 模板方法模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Template Method 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Template Method 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Template Method 元数据：意图、角色、7 变体与推荐入口
│   │   ├── visitor/  # 访问者模式（AST 节点导出）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── behavioral/  # 行为型模式组（11 种）
│   │   │   │               ├── visitor/  # 访问者公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── visitor.hpp  # Visitor 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.behavioral.visitor
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Visitor 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 访问者模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Visitor 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Visitor 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Visitor 元数据：意图、角色、7 变体与推荐入口
│   │   └── CMakeLists.txt  # 汇总本组各模式子目录
│   ├── creational/  # 创建型模式组（5 种）
│   │   ├── abstract_factory/  # 抽象工厂模式（UI 主题（按钮+复选框））：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── creational/  # 创建型模式组（5 种）
│   │   │   │               ├── abstract_factory/  # 抽象工厂公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── abstract_factory.hpp  # Abstract Factory 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.creational.abstract_factory
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Abstract Factory 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 抽象工厂模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Abstract Factory 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Abstract Factory 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Abstract Factory 元数据：意图、角色、7 变体与推荐入口
│   │   ├── builder/  # 建造者模式（HTTP 请求构造）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── creational/  # 创建型模式组（5 种）
│   │   │   │               ├── builder/  # 建造者公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── builder.hpp  # Builder 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.creational.builder
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Builder 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 建造者模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Builder 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Builder 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Builder 元数据：意图、角色、7 变体与推荐入口
│   │   ├── factory_method/  # 工厂方法模式（跨平台对话框按钮）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── creational/  # 创建型模式组（5 种）
│   │   │   │               ├── factory_method/  # 工厂方法公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── factory_method.hpp  # Factory Method 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.creational.factory_method
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Factory Method 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 工厂方法模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Factory Method 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Factory Method 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Factory Method 元数据：意图、角色、7 变体与推荐入口
│   │   ├── prototype/  # 原型模式（图形形状注册表）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── creational/  # 创建型模式组（5 种）
│   │   │   │               ├── prototype/  # 原型公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── prototype.hpp  # Prototype 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.creational.prototype
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Prototype 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 原型模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Prototype 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Prototype 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Prototype 元数据：意图、角色、7 变体与推荐入口
│   │   ├── singleton/  # 单例模式（进程内配置中心）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── creational/  # 创建型模式组（5 种）
│   │   │   │               ├── singleton/  # 单例公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── singleton.hpp  # Singleton 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.creational.singleton
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Singleton 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 单例模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Singleton 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Singleton 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Singleton 元数据：意图、角色、7 变体与推荐入口
│   │   └── CMakeLists.txt  # 汇总本组各模式子目录
│   ├── structural/  # 结构型模式组（7 种）
│   │   ├── adapter/  # 适配器模式（旧日志库接入新接口）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── structural/  # 结构型模式组（7 种）
│   │   │   │               ├── adapter/  # 适配器公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── adapter.hpp  # Adapter 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.structural.adapter
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Adapter 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 适配器模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Adapter 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Adapter 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Adapter 元数据：意图、角色、7 变体与推荐入口
│   │   ├── bridge/  # 桥接模式（形状 × 渲染后端）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── structural/  # 结构型模式组（7 种）
│   │   │   │               ├── bridge/  # 桥接公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── bridge.hpp  # Bridge 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.structural.bridge
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Bridge 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 桥接模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Bridge 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Bridge 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Bridge 元数据：意图、角色、7 变体与推荐入口
│   │   ├── composite/  # 组合模式（图形组与叶子）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── structural/  # 结构型模式组（7 种）
│   │   │   │               ├── composite/  # 组合公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── composite.hpp  # Composite 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.structural.composite
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Composite 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 组合模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Composite 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Composite 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Composite 元数据：意图、角色、7 变体与推荐入口
│   │   ├── decorator/  # 装饰器模式（数据流读写装饰）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── structural/  # 结构型模式组（7 种）
│   │   │   │               ├── decorator/  # 装饰器公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── decorator.hpp  # Decorator 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.structural.decorator
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Decorator 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 装饰器模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Decorator 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Decorator 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Decorator 元数据：意图、角色、7 变体与推荐入口
│   │   ├── facade/  # 外观模式（媒体播放子系统）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── structural/  # 结构型模式组（7 种）
│   │   │   │               ├── facade/  # 外观公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── facade.hpp  # Facade 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.structural.facade
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Facade 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 外观模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Facade 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Facade 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Facade 元数据：意图、角色、7 变体与推荐入口
│   │   ├── flyweight/  # 享元模式（字符字形共享）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── structural/  # 结构型模式组（7 种）
│   │   │   │               ├── flyweight/  # 享元公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── flyweight.hpp  # Flyweight 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.structural.flyweight
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Flyweight 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 享元模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Flyweight 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Flyweight 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Flyweight 元数据：意图、角色、7 变体与推荐入口
│   │   ├── proxy/  # 代理模式（大文档懒加载）：7 实现单元、文档与图
│   │   │   ├── include/  # 公共头文件根（cpp23p/ 命名空间路径）
│   │   │   │   └── cpp23p/  # cpp23p 命名空间根
│   │   │   │       └── patterns/  # 模式公共头路径
│   │   │   │           └── structural/  # 结构型模式组（7 种）
│   │   │   │               ├── proxy/  # 代理公共头与 variants/ 实现真身
│   │   │   │               │   └── variants/  # 6 个可编译变体实现真身（header-only）
│   │   │   │               │       ├── classic.hpp  # 实现真身 · classic：传统 OOP 基线（虚函数/继承/多态）
│   │   │   │               │       ├── concepts.hpp  # 实现真身 · concepts：concepts 约束 + 编译期断言
│   │   │   │               │       ├── coroutine.hpp  # 实现真身 · coroutine：coroutines/generator 惰性序列
│   │   │   │               │       ├── crtp.hpp  # 实现真身 · crtp：CRTP 静态多态（零虚函数开销）
│   │   │   │               │       ├── ranges.hpp  # 实现真身 · ranges：ranges/views 函数式管线
│   │   │   │               │       └── value_semantics.hpp  # 实现真身 · value_semantics：值语义 + variant/expected 错误通道
│   │   │   │               └── proxy.hpp  # Proxy 推荐入口：聚合导出该模式 6 个变体
│   │   │   ├── variants/  # 规划路径转发头 + 命名模块接口
│   │   │   │   ├── classic.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── concepts.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── coroutine.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── crtp.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   ├── modules.cppm  # 命名模块变体：export module cpp23p.patterns.structural.proxy
│   │   │   │   ├── ranges.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   │   └── value_semantics.hpp  # 规划路径转发头（指向同名实现真身）
│   │   │   ├── CMakeLists.txt  # 注册 Proxy 的 INTERFACE 库、demo/test 目标与 ctest 用例
│   │   │   ├── README.md  # 代理模式说明（含 mermaid + plantuml 双图）
│   │   │   ├── diagram.mmd  # Proxy 的 mermaid 类图/结构图
│   │   │   ├── diagram.puml  # Proxy 的 PlantUML 类图/结构图
│   │   │   └── manifest.json  # Proxy 元数据：意图、角色、7 变体与推荐入口
│   │   └── CMakeLists.txt  # 汇总本组各模式子目录
│   └── CMakeLists.txt  # 汇总三组模式子目录
├── tests/  # 23 个单元测试源码
│   ├── unit/  # 按模式分组的 ctest 单元
│   │   ├── behavioral/  # 行为型组 11 个模式的单元测试
│   │   │   ├── chain_of_responsibility_test.cpp  # chain of responsibility 模式 13 条断言单元测试（ctest）
│   │   │   ├── command_test.cpp  # command 模式 13 条断言单元测试（ctest）
│   │   │   ├── interpreter_test.cpp  # interpreter 模式 13 条断言单元测试（ctest）
│   │   │   ├── iterator_test.cpp  # iterator 模式 13 条断言单元测试（ctest）
│   │   │   ├── mediator_test.cpp  # mediator 模式 13 条断言单元测试（ctest）
│   │   │   ├── memento_test.cpp  # memento 模式 13 条断言单元测试（ctest）
│   │   │   ├── observer_test.cpp  # observer 模式 13 条断言单元测试（ctest）
│   │   │   ├── state_test.cpp  # state 模式 13 条断言单元测试（ctest）
│   │   │   ├── strategy_test.cpp  # strategy 模式 13 条断言单元测试（ctest）
│   │   │   ├── template_method_test.cpp  # template method 模式 13 条断言单元测试（ctest）
│   │   │   └── visitor_test.cpp  # visitor 模式 13 条断言单元测试（ctest）
│   │   ├── creational/  # 创建型组 5 个模式的单元测试
│   │   │   ├── abstract_factory_test.cpp  # abstract factory 模式 13 条断言单元测试（ctest）
│   │   │   ├── builder_test.cpp  # builder 模式 13 条断言单元测试（ctest）
│   │   │   ├── factory_method_test.cpp  # factory method 模式 13 条断言单元测试（ctest）
│   │   │   ├── prototype_test.cpp  # prototype 模式 13 条断言单元测试（ctest）
│   │   │   └── singleton_test.cpp  # singleton 模式 13 条断言单元测试（ctest）
│   │   └── structural/  # 结构型组 7 个模式的单元测试
│   │       ├── adapter_test.cpp  # adapter 模式 13 条断言单元测试（ctest）
│   │       ├── bridge_test.cpp  # bridge 模式 13 条断言单元测试（ctest）
│   │       ├── composite_test.cpp  # composite 模式 13 条断言单元测试（ctest）
│   │       ├── decorator_test.cpp  # decorator 模式 13 条断言单元测试（ctest）
│   │       ├── facade_test.cpp  # facade 模式 13 条断言单元测试（ctest）
│   │       ├── flyweight_test.cpp  # flyweight 模式 13 条断言单元测试（ctest）
│   │       └── proxy_test.cpp  # proxy 模式 13 条断言单元测试（ctest）
│   └── CMakeLists.txt  # 占位说明：测试目标由各模式目录注册
├── tools/  # 代码生成器与实测验证脚本
│   ├── gen/  # 全量产物生成器（数据 + 模板）
│   │   ├── data_behavioral.py  # 11 个行为型模式的实现数据
│   │   ├── data_creational.py  # 5 个创建型模式的实现数据
│   │   ├── data_structural.py  # 7 个结构型模式的实现数据
│   │   ├── doc_templates.py  # README / manifest / 图文档模板
│   │   ├── gen_all.py  # 生成入口：读三组数据并幂等写出全部产物
│   │   ├── generated_files.json  # 生成产物清单（幂等校验）
│   │   ├── project_templates.py  # CMake / CI / 指南等工程级模板
│   │   └── variant_templates.py  # 6 类变体与模块接口代码模板
│   ├── verify.py  # 全量验证：24 合并 TU 语法 + 46 demo/test 构建运行
│   └── verify_modules.py  # 25 个命名模块接口编译与 BMI 生成验证
├── util/  # 通用工具头（INTERFACE 库）
│   ├── include/  # 工具头根
│   │   └── cpp23p/  # cpp23p 命名空间根
│   │       ├── util/  # 通用 concepts / traits / 断言
│   │       │   ├── assert.hpp  # 运行期断言与消息
│   │       │   ├── concepts.hpp  # 跨模式共用 concepts 定义
│   │       │   ├── type_traits.hpp  # 类型特征与检测惯用法
│   │       │   └── uuid.hpp  # 简易 UUID / 标识生成
│   │       └── test.hpp  # 轻量断言宏 CPP23P_CHECK（无第三方框架）
│   └── CMakeLists.txt  # cpp23p::util INTERFACE 库定义
├── .clang-format  # 代码格式化规则（LLVM 风格 + 项目调整）
├── .clang-tidy  # 静态检查规则集（modernize / bugprone 等）
├── .gitattributes  # 换行符与文件类型标记（LF / 二进制）
├── .gitignore  # 忽略构建产物、IDE 配置与 BMI 缓存
├── ARCHITECTURE.md  # 带逐项注释的完整工程结构图（本文件）
├── CMakeLists.txt  # 顶层构建入口：C++23、选项、探针与测试注册
├── CMakePresets.json  # 配置/构建/测试预设（平台 × 编译器矩阵）
├── CONTRIBUTING.md  # 贡献流程：分支、提交、编码与文档规范
├── code-readme.md  # 面向新开发者的源码阅读与上手指南（本文档体系入口）
├── README.md  # 项目概览、目录导航与技术基线
└── vcpkg.json  # vcpkg manifest 依赖声明（可选路径）
```

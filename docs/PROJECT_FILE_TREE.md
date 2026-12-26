# 项目完整目录结构

```text
cpp23-patterns/
├── .clang-format
├── .clang-tidy
├── .gitattributes
├── .github/
│   └── workflows/
│       ├── ci.yml
│       ├── clang-tidy.yml
│       ├── coverage.yml
│       ├── modules.yml
│       └── sanitizers.yml
├── .gitignore
├── ADR/
│   ├── 0001-toolchain-baseline.md
│   ├── 0002-modules-optional.md
│   ├── 0003-compat-probes.md
│   ├── 0004-full-implementation-matrix.md
│   ├── 0005-dual-diagram-docs.md
│   └── README.md
├── CMakeLists.txt
├── CMakePresets.json
├── CONTRIBUTING.md
├── README.md
├── bench/
│   └── README.md
├── cmake/
│   ├── Deps.cmake
│   ├── FeatureProbe.cmake
│   ├── ModulesSupport.cmake
│   ├── PatternManifest.cmake
│   ├── Sanitizers.cmake
│   └── Warnings.cmake
├── compat/
│   ├── CMakeLists.txt
│   └── include/
│       └── cpp23p/
│           └── compat/
│               ├── expected.hpp
│               ├── flat_map.hpp
│               ├── generator.hpp
│               ├── mdspan.hpp
│               └── print.hpp
├── demos/
│   ├── CMakeLists.txt
│   ├── behavioral/
│   │   ├── chain_of_responsibility_demo.cpp
│   │   ├── command_demo.cpp
│   │   ├── interpreter_demo.cpp
│   │   ├── iterator_demo.cpp
│   │   ├── mediator_demo.cpp
│   │   ├── memento_demo.cpp
│   │   ├── observer_demo.cpp
│   │   ├── state_demo.cpp
│   │   ├── strategy_demo.cpp
│   │   ├── template_method_demo.cpp
│   │   └── visitor_demo.cpp
│   ├── creational/
│   │   ├── abstract_factory_demo.cpp
│   │   ├── builder_demo.cpp
│   │   ├── factory_method_demo.cpp
│   │   ├── prototype_demo.cpp
│   │   └── singleton_demo.cpp
│   └── structural/
│       ├── adapter_demo.cpp
│       ├── bridge_demo.cpp
│       ├── composite_demo.cpp
│       ├── decorator_demo.cpp
│       ├── facade_demo.cpp
│       ├── flyweight_demo.cpp
│       └── proxy_demo.cpp
├── docs/
│   ├── BUILD_GUIDE.md
│   ├── CI_GUIDE.md
│   ├── CODING_STYLE.md
│   ├── COMPAT_SHIMS.md
│   ├── Cpp23设计模式全覆盖项目规划.md
│   ├── Doxyfile
│   ├── IMPLEMENTATION_MATRIX.md
│   ├── MODULES_GUIDE.md
│   ├── MODULE_VERIFICATION_REPORT.md
│   ├── TEST_STRATEGY.md
│   ├── UBUNTU_GCC16_VALIDATION.md
│   ├── VARIANT_DECISION_GUIDE.md
│   ├── VERIFICATION_REPORT.md
│   ├── diagrams/
│   │   ├── README.md
│   │   ├── architecture.mmd
│   │   ├── architecture.puml
│   │   ├── build_flow.mmd
│   │   ├── ci_pipeline.mmd
│   │   ├── groups.puml
│   │   ├── layered.mmd
│   │   ├── modules_deps.puml
│   │   ├── roadmap.mmd
│   │   ├── sequence_dispatch.puml
│   │   ├── state_transitions.mmd
│   │   └── variant_matrix.mmd
│   ├── figures/
│   │   ├── fig_feature_baseline.png
│   │   └── fig_pattern_variant_matrix.png
│   └── patterns_index.md
├── gcm.cache/
│   ├── cpp23p-patterns.gcm
│   ├── cpp23p.gcm
│   ├── cpp23p.patterns.behavioral.chain_of_responsibility.gcm
│   ├── cpp23p.patterns.behavioral.command.gcm
│   ├── cpp23p.patterns.behavioral.interpreter.gcm
│   ├── cpp23p.patterns.behavioral.iterator.gcm
│   ├── cpp23p.patterns.behavioral.mediator.gcm
│   ├── cpp23p.patterns.behavioral.memento.gcm
│   ├── cpp23p.patterns.behavioral.observer.gcm
│   ├── cpp23p.patterns.behavioral.state.gcm
│   ├── cpp23p.patterns.behavioral.strategy.gcm
│   ├── cpp23p.patterns.behavioral.template_method.gcm
│   ├── cpp23p.patterns.behavioral.visitor.gcm
│   ├── cpp23p.patterns.creational.abstract_factory.gcm
│   ├── cpp23p.patterns.creational.builder.gcm
│   ├── cpp23p.patterns.creational.factory_method.gcm
│   ├── cpp23p.patterns.creational.prototype.gcm
│   ├── cpp23p.patterns.creational.singleton.gcm
│   ├── cpp23p.patterns.structural.adapter.gcm
│   ├── cpp23p.patterns.structural.bridge.gcm
│   ├── cpp23p.patterns.structural.composite.gcm
│   ├── cpp23p.patterns.structural.decorator.gcm
│   ├── cpp23p.patterns.structural.facade.gcm
│   ├── cpp23p.patterns.structural.flyweight.gcm
│   └── cpp23p.patterns.structural.proxy.gcm
├── modules/
│   ├── CMakeLists.txt
│   ├── cpp23p.cppm
│   └── patterns.cppm
├── patterns/
│   ├── CMakeLists.txt
│   ├── behavioral/
│   │   ├── CMakeLists.txt
│   │   ├── chain_of_responsibility/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── chain_of_responsibility/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── chain_of_responsibility.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── command/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── command/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── command.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── interpreter/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── interpreter/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── interpreter.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── iterator/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── iterator/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── iterator.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── mediator/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── mediator/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── mediator.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── memento/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── memento/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── memento.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── observer/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── observer/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── observer.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── state/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── state/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── state.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── strategy/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── strategy/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── strategy.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── template_method/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── behavioral/
│   │   │   │               ├── template_method/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── template_method.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   └── visitor/
│   │       ├── CMakeLists.txt
│   │       ├── README.md
│   │       ├── diagram.mmd
│   │       ├── diagram.puml
│   │       ├── include/
│   │       │   └── cpp23p/
│   │       │       └── patterns/
│   │       │           └── behavioral/
│   │       │               ├── visitor/
│   │       │               │   └── variants/
│   │       │               │       ├── classic.hpp
│   │       │               │       ├── concepts.hpp
│   │       │               │       ├── coroutine.hpp
│   │       │               │       ├── crtp.hpp
│   │       │               │       ├── ranges.hpp
│   │       │               │       └── value_semantics.hpp
│   │       │               └── visitor.hpp
│   │       ├── manifest.json
│   │       └── variants/
│   │           ├── classic.hpp
│   │           ├── concepts.hpp
│   │           ├── coroutine.hpp
│   │           ├── crtp.hpp
│   │           ├── modules.cppm
│   │           ├── ranges.hpp
│   │           └── value_semantics.hpp
│   ├── creational/
│   │   ├── CMakeLists.txt
│   │   ├── abstract_factory/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── creational/
│   │   │   │               ├── abstract_factory/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── abstract_factory.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── builder/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── creational/
│   │   │   │               ├── builder/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── builder.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── factory_method/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── creational/
│   │   │   │               ├── factory_method/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── factory_method.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   ├── prototype/
│   │   │   ├── CMakeLists.txt
│   │   │   ├── README.md
│   │   │   ├── diagram.mmd
│   │   │   ├── diagram.puml
│   │   │   ├── include/
│   │   │   │   └── cpp23p/
│   │   │   │       └── patterns/
│   │   │   │           └── creational/
│   │   │   │               ├── prototype/
│   │   │   │               │   └── variants/
│   │   │   │               │       ├── classic.hpp
│   │   │   │               │       ├── concepts.hpp
│   │   │   │               │       ├── coroutine.hpp
│   │   │   │               │       ├── crtp.hpp
│   │   │   │               │       ├── ranges.hpp
│   │   │   │               │       └── value_semantics.hpp
│   │   │   │               └── prototype.hpp
│   │   │   ├── manifest.json
│   │   │   └── variants/
│   │   │       ├── classic.hpp
│   │   │       ├── concepts.hpp
│   │   │       ├── coroutine.hpp
│   │   │       ├── crtp.hpp
│   │   │       ├── modules.cppm
│   │   │       ├── ranges.hpp
│   │   │       └── value_semantics.hpp
│   │   └── singleton/
│   │       ├── CMakeLists.txt
│   │       ├── README.md
│   │       ├── diagram.mmd
│   │       ├── diagram.puml
│   │       ├── include/
│   │       │   └── cpp23p/
│   │       │       └── patterns/
│   │       │           └── creational/
│   │       │               ├── singleton/
│   │       │               │   └── variants/
│   │       │               │       ├── classic.hpp
│   │       │               │       ├── concepts.hpp
│   │       │               │       ├── coroutine.hpp
│   │       │               │       ├── crtp.hpp
│   │       │               │       ├── ranges.hpp
│   │       │               │       └── value_semantics.hpp
│   │       │               └── singleton.hpp
│   │       ├── manifest.json
│   │       └── variants/
│   │           ├── classic.hpp
│   │           ├── concepts.hpp
│   │           ├── coroutine.hpp
│   │           ├── crtp.hpp
│   │           ├── modules.cppm
│   │           ├── ranges.hpp
│   │           └── value_semantics.hpp
│   └── structural/
│       ├── CMakeLists.txt
│       ├── adapter/
│       │   ├── CMakeLists.txt
│       │   ├── README.md
│       │   ├── diagram.mmd
│       │   ├── diagram.puml
│       │   ├── include/
│       │   │   └── cpp23p/
│       │   │       └── patterns/
│       │   │           └── structural/
│       │   │               ├── adapter/
│       │   │               │   └── variants/
│       │   │               │       ├── classic.hpp
│       │   │               │       ├── concepts.hpp
│       │   │               │       ├── coroutine.hpp
│       │   │               │       ├── crtp.hpp
│       │   │               │       ├── ranges.hpp
│       │   │               │       └── value_semantics.hpp
│       │   │               └── adapter.hpp
│       │   ├── manifest.json
│       │   └── variants/
│       │       ├── classic.hpp
│       │       ├── concepts.hpp
│       │       ├── coroutine.hpp
│       │       ├── crtp.hpp
│       │       ├── modules.cppm
│       │       ├── ranges.hpp
│       │       └── value_semantics.hpp
│       ├── bridge/
│       │   ├── CMakeLists.txt
│       │   ├── README.md
│       │   ├── diagram.mmd
│       │   ├── diagram.puml
│       │   ├── include/
│       │   │   └── cpp23p/
│       │   │       └── patterns/
│       │   │           └── structural/
│       │   │               ├── bridge/
│       │   │               │   └── variants/
│       │   │               │       ├── classic.hpp
│       │   │               │       ├── concepts.hpp
│       │   │               │       ├── coroutine.hpp
│       │   │               │       ├── crtp.hpp
│       │   │               │       ├── ranges.hpp
│       │   │               │       └── value_semantics.hpp
│       │   │               └── bridge.hpp
│       │   ├── manifest.json
│       │   └── variants/
│       │       ├── classic.hpp
│       │       ├── concepts.hpp
│       │       ├── coroutine.hpp
│       │       ├── crtp.hpp
│       │       ├── modules.cppm
│       │       ├── ranges.hpp
│       │       └── value_semantics.hpp
│       ├── composite/
│       │   ├── CMakeLists.txt
│       │   ├── README.md
│       │   ├── diagram.mmd
│       │   ├── diagram.puml
│       │   ├── include/
│       │   │   └── cpp23p/
│       │   │       └── patterns/
│       │   │           └── structural/
│       │   │               ├── composite/
│       │   │               │   └── variants/
│       │   │               │       ├── classic.hpp
│       │   │               │       ├── concepts.hpp
│       │   │               │       ├── coroutine.hpp
│       │   │               │       ├── crtp.hpp
│       │   │               │       ├── ranges.hpp
│       │   │               │       └── value_semantics.hpp
│       │   │               └── composite.hpp
│       │   ├── manifest.json
│       │   └── variants/
│       │       ├── classic.hpp
│       │       ├── concepts.hpp
│       │       ├── coroutine.hpp
│       │       ├── crtp.hpp
│       │       ├── modules.cppm
│       │       ├── ranges.hpp
│       │       └── value_semantics.hpp
│       ├── decorator/
│       │   ├── CMakeLists.txt
│       │   ├── README.md
│       │   ├── diagram.mmd
│       │   ├── diagram.puml
│       │   ├── include/
│       │   │   └── cpp23p/
│       │   │       └── patterns/
│       │   │           └── structural/
│       │   │               ├── decorator/
│       │   │               │   └── variants/
│       │   │               │       ├── classic.hpp
│       │   │               │       ├── concepts.hpp
│       │   │               │       ├── coroutine.hpp
│       │   │               │       ├── crtp.hpp
│       │   │               │       ├── ranges.hpp
│       │   │               │       └── value_semantics.hpp
│       │   │               └── decorator.hpp
│       │   ├── manifest.json
│       │   └── variants/
│       │       ├── classic.hpp
│       │       ├── concepts.hpp
│       │       ├── coroutine.hpp
│       │       ├── crtp.hpp
│       │       ├── modules.cppm
│       │       ├── ranges.hpp
│       │       └── value_semantics.hpp
│       ├── facade/
│       │   ├── CMakeLists.txt
│       │   ├── README.md
│       │   ├── diagram.mmd
│       │   ├── diagram.puml
│       │   ├── include/
│       │   │   └── cpp23p/
│       │   │       └── patterns/
│       │   │           └── structural/
│       │   │               ├── facade/
│       │   │               │   └── variants/
│       │   │               │       ├── classic.hpp
│       │   │               │       ├── concepts.hpp
│       │   │               │       ├── coroutine.hpp
│       │   │               │       ├── crtp.hpp
│       │   │               │       ├── ranges.hpp
│       │   │               │       └── value_semantics.hpp
│       │   │               └── facade.hpp
│       │   ├── manifest.json
│       │   └── variants/
│       │       ├── classic.hpp
│       │       ├── concepts.hpp
│       │       ├── coroutine.hpp
│       │       ├── crtp.hpp
│       │       ├── modules.cppm
│       │       ├── ranges.hpp
│       │       └── value_semantics.hpp
│       ├── flyweight/
│       │   ├── CMakeLists.txt
│       │   ├── README.md
│       │   ├── diagram.mmd
│       │   ├── diagram.puml
│       │   ├── include/
│       │   │   └── cpp23p/
│       │   │       └── patterns/
│       │   │           └── structural/
│       │   │               ├── flyweight/
│       │   │               │   └── variants/
│       │   │               │       ├── classic.hpp
│       │   │               │       ├── concepts.hpp
│       │   │               │       ├── coroutine.hpp
│       │   │               │       ├── crtp.hpp
│       │   │               │       ├── ranges.hpp
│       │   │               │       └── value_semantics.hpp
│       │   │               └── flyweight.hpp
│       │   ├── manifest.json
│       │   └── variants/
│       │       ├── classic.hpp
│       │       ├── concepts.hpp
│       │       ├── coroutine.hpp
│       │       ├── crtp.hpp
│       │       ├── modules.cppm
│       │       ├── ranges.hpp
│       │       └── value_semantics.hpp
│       └── proxy/
│           ├── CMakeLists.txt
│           ├── README.md
│           ├── diagram.mmd
│           ├── diagram.puml
│           ├── include/
│           │   └── cpp23p/
│           │       └── patterns/
│           │           └── structural/
│           │               ├── proxy/
│           │               │   └── variants/
│           │               │       ├── classic.hpp
│           │               │       ├── concepts.hpp
│           │               │       ├── coroutine.hpp
│           │               │       ├── crtp.hpp
│           │               │       ├── ranges.hpp
│           │               │       └── value_semantics.hpp
│           │               └── proxy.hpp
│           ├── manifest.json
│           └── variants/
│               ├── classic.hpp
│               ├── concepts.hpp
│               ├── coroutine.hpp
│               ├── crtp.hpp
│               ├── modules.cppm
│               ├── ranges.hpp
│               └── value_semantics.hpp
├── tests/
│   ├── CMakeLists.txt
│   └── unit/
│       ├── behavioral/
│       │   ├── chain_of_responsibility_test.cpp
│       │   ├── command_test.cpp
│       │   ├── interpreter_test.cpp
│       │   ├── iterator_test.cpp
│       │   ├── mediator_test.cpp
│       │   ├── memento_test.cpp
│       │   ├── observer_test.cpp
│       │   ├── state_test.cpp
│       │   ├── strategy_test.cpp
│       │   ├── template_method_test.cpp
│       │   └── visitor_test.cpp
│       ├── creational/
│       │   ├── abstract_factory_test.cpp
│       │   ├── builder_test.cpp
│       │   ├── factory_method_test.cpp
│       │   ├── prototype_test.cpp
│       │   └── singleton_test.cpp
│       └── structural/
│           ├── adapter_test.cpp
│           ├── bridge_test.cpp
│           ├── composite_test.cpp
│           ├── decorator_test.cpp
│           ├── facade_test.cpp
│           ├── flyweight_test.cpp
│           └── proxy_test.cpp
├── tools/
│   ├── gen/
│   │   ├── data_behavioral.py
│   │   ├── data_creational.py
│   │   ├── data_structural.py
│   │   ├── doc_templates.py
│   │   ├── gen_all.py
│   │   ├── generated_files.json
│   │   ├── project_templates.py
│   │   └── variant_templates.py
│   ├── verify.py
│   └── verify_modules.py
├── util/
│   ├── CMakeLists.txt
│   └── include/
│       └── cpp23p/
│           ├── test.hpp
│           └── util/
│               ├── assert.hpp
│               ├── concepts.hpp
│               ├── type_traits.hpp
│               └── uuid.hpp
└── vcpkg.json
```

# 全量实现清单（23 × 7 = 161）

> 本清单由 `tools/gen/gen_all.py` 从 23 份 `manifest.json` 汇总；★=推荐（规划矩阵 ●），○=全量补齐（矩阵 –），全部有可编译实现。

| # | 分组 | 模式 | 变体 | 推荐 | 文件 |
|---|---|---|---|---|---|
| 1 | 创建型 | Singleton | `classic` | ★ | `patterns/creational/singleton/variants/classic.hpp` |
| 2 | 创建型 | Singleton | `concepts` | ★ | `patterns/creational/singleton/variants/concepts.hpp` |
| 3 | 创建型 | Singleton | `crtp` | ★ | `patterns/creational/singleton/variants/crtp.hpp` |
| 4 | 创建型 | Singleton | `ranges` | ★ | `patterns/creational/singleton/variants/ranges.hpp` |
| 5 | 创建型 | Singleton | `modules` | ★ | `patterns/creational/singleton/variants/modules.cppm` |
| 6 | 创建型 | Singleton | `coroutine` | ★ | `patterns/creational/singleton/variants/coroutine.hpp` |
| 7 | 创建型 | Singleton | `value_semantics` | ★ | `patterns/creational/singleton/variants/value_semantics.hpp` |
| 8 | 创建型 | Factory Method | `classic` | ★ | `patterns/creational/factory_method/variants/classic.hpp` |
| 9 | 创建型 | Factory Method | `concepts` | ★ | `patterns/creational/factory_method/variants/concepts.hpp` |
| 10 | 创建型 | Factory Method | `crtp` | ★ | `patterns/creational/factory_method/variants/crtp.hpp` |
| 11 | 创建型 | Factory Method | `ranges` | ★ | `patterns/creational/factory_method/variants/ranges.hpp` |
| 12 | 创建型 | Factory Method | `modules` | ★ | `patterns/creational/factory_method/variants/modules.cppm` |
| 13 | 创建型 | Factory Method | `coroutine` | ★ | `patterns/creational/factory_method/variants/coroutine.hpp` |
| 14 | 创建型 | Factory Method | `value_semantics` | ★ | `patterns/creational/factory_method/variants/value_semantics.hpp` |
| 15 | 创建型 | Abstract Factory | `classic` | ★ | `patterns/creational/abstract_factory/variants/classic.hpp` |
| 16 | 创建型 | Abstract Factory | `concepts` | ★ | `patterns/creational/abstract_factory/variants/concepts.hpp` |
| 17 | 创建型 | Abstract Factory | `crtp` | ★ | `patterns/creational/abstract_factory/variants/crtp.hpp` |
| 18 | 创建型 | Abstract Factory | `ranges` | ★ | `patterns/creational/abstract_factory/variants/ranges.hpp` |
| 19 | 创建型 | Abstract Factory | `modules` | ★ | `patterns/creational/abstract_factory/variants/modules.cppm` |
| 20 | 创建型 | Abstract Factory | `coroutine` | ○ | `patterns/creational/abstract_factory/variants/coroutine.hpp` |
| 21 | 创建型 | Abstract Factory | `value_semantics` | ★ | `patterns/creational/abstract_factory/variants/value_semantics.hpp` |
| 22 | 创建型 | Builder | `classic` | ★ | `patterns/creational/builder/variants/classic.hpp` |
| 23 | 创建型 | Builder | `concepts` | ★ | `patterns/creational/builder/variants/concepts.hpp` |
| 24 | 创建型 | Builder | `crtp` | ★ | `patterns/creational/builder/variants/crtp.hpp` |
| 25 | 创建型 | Builder | `ranges` | ★ | `patterns/creational/builder/variants/ranges.hpp` |
| 26 | 创建型 | Builder | `modules` | ★ | `patterns/creational/builder/variants/modules.cppm` |
| 27 | 创建型 | Builder | `coroutine` | ★ | `patterns/creational/builder/variants/coroutine.hpp` |
| 28 | 创建型 | Builder | `value_semantics` | ★ | `patterns/creational/builder/variants/value_semantics.hpp` |
| 29 | 创建型 | Prototype | `classic` | ★ | `patterns/creational/prototype/variants/classic.hpp` |
| 30 | 创建型 | Prototype | `concepts` | ★ | `patterns/creational/prototype/variants/concepts.hpp` |
| 31 | 创建型 | Prototype | `crtp` | ★ | `patterns/creational/prototype/variants/crtp.hpp` |
| 32 | 创建型 | Prototype | `ranges` | ★ | `patterns/creational/prototype/variants/ranges.hpp` |
| 33 | 创建型 | Prototype | `modules` | ★ | `patterns/creational/prototype/variants/modules.cppm` |
| 34 | 创建型 | Prototype | `coroutine` | ○ | `patterns/creational/prototype/variants/coroutine.hpp` |
| 35 | 创建型 | Prototype | `value_semantics` | ★ | `patterns/creational/prototype/variants/value_semantics.hpp` |
| 36 | 结构型 | Adapter | `classic` | ★ | `patterns/structural/adapter/variants/classic.hpp` |
| 37 | 结构型 | Adapter | `concepts` | ★ | `patterns/structural/adapter/variants/concepts.hpp` |
| 38 | 结构型 | Adapter | `crtp` | ★ | `patterns/structural/adapter/variants/crtp.hpp` |
| 39 | 结构型 | Adapter | `ranges` | ★ | `patterns/structural/adapter/variants/ranges.hpp` |
| 40 | 结构型 | Adapter | `modules` | ★ | `patterns/structural/adapter/variants/modules.cppm` |
| 41 | 结构型 | Adapter | `coroutine` | ★ | `patterns/structural/adapter/variants/coroutine.hpp` |
| 42 | 结构型 | Adapter | `value_semantics` | ★ | `patterns/structural/adapter/variants/value_semantics.hpp` |
| 43 | 结构型 | Bridge | `classic` | ★ | `patterns/structural/bridge/variants/classic.hpp` |
| 44 | 结构型 | Bridge | `concepts` | ★ | `patterns/structural/bridge/variants/concepts.hpp` |
| 45 | 结构型 | Bridge | `crtp` | ★ | `patterns/structural/bridge/variants/crtp.hpp` |
| 46 | 结构型 | Bridge | `ranges` | ★ | `patterns/structural/bridge/variants/ranges.hpp` |
| 47 | 结构型 | Bridge | `modules` | ★ | `patterns/structural/bridge/variants/modules.cppm` |
| 48 | 结构型 | Bridge | `coroutine` | ○ | `patterns/structural/bridge/variants/coroutine.hpp` |
| 49 | 结构型 | Bridge | `value_semantics` | ★ | `patterns/structural/bridge/variants/value_semantics.hpp` |
| 50 | 结构型 | Composite | `classic` | ★ | `patterns/structural/composite/variants/classic.hpp` |
| 51 | 结构型 | Composite | `concepts` | ★ | `patterns/structural/composite/variants/concepts.hpp` |
| 52 | 结构型 | Composite | `crtp` | ★ | `patterns/structural/composite/variants/crtp.hpp` |
| 53 | 结构型 | Composite | `ranges` | ★ | `patterns/structural/composite/variants/ranges.hpp` |
| 54 | 结构型 | Composite | `modules` | ★ | `patterns/structural/composite/variants/modules.cppm` |
| 55 | 结构型 | Composite | `coroutine` | ★ | `patterns/structural/composite/variants/coroutine.hpp` |
| 56 | 结构型 | Composite | `value_semantics` | ★ | `patterns/structural/composite/variants/value_semantics.hpp` |
| 57 | 结构型 | Decorator | `classic` | ★ | `patterns/structural/decorator/variants/classic.hpp` |
| 58 | 结构型 | Decorator | `concepts` | ★ | `patterns/structural/decorator/variants/concepts.hpp` |
| 59 | 结构型 | Decorator | `crtp` | ★ | `patterns/structural/decorator/variants/crtp.hpp` |
| 60 | 结构型 | Decorator | `ranges` | ★ | `patterns/structural/decorator/variants/ranges.hpp` |
| 61 | 结构型 | Decorator | `modules` | ★ | `patterns/structural/decorator/variants/modules.cppm` |
| 62 | 结构型 | Decorator | `coroutine` | ★ | `patterns/structural/decorator/variants/coroutine.hpp` |
| 63 | 结构型 | Decorator | `value_semantics` | ★ | `patterns/structural/decorator/variants/value_semantics.hpp` |
| 64 | 结构型 | Facade | `classic` | ★ | `patterns/structural/facade/variants/classic.hpp` |
| 65 | 结构型 | Facade | `concepts` | ○ | `patterns/structural/facade/variants/concepts.hpp` |
| 66 | 结构型 | Facade | `crtp` | ○ | `patterns/structural/facade/variants/crtp.hpp` |
| 67 | 结构型 | Facade | `ranges` | ★ | `patterns/structural/facade/variants/ranges.hpp` |
| 68 | 结构型 | Facade | `modules` | ★ | `patterns/structural/facade/variants/modules.cppm` |
| 69 | 结构型 | Facade | `coroutine` | ★ | `patterns/structural/facade/variants/coroutine.hpp` |
| 70 | 结构型 | Facade | `value_semantics` | ★ | `patterns/structural/facade/variants/value_semantics.hpp` |
| 71 | 结构型 | Flyweight | `classic` | ★ | `patterns/structural/flyweight/variants/classic.hpp` |
| 72 | 结构型 | Flyweight | `concepts` | ★ | `patterns/structural/flyweight/variants/concepts.hpp` |
| 73 | 结构型 | Flyweight | `crtp` | ★ | `patterns/structural/flyweight/variants/crtp.hpp` |
| 74 | 结构型 | Flyweight | `ranges` | ★ | `patterns/structural/flyweight/variants/ranges.hpp` |
| 75 | 结构型 | Flyweight | `modules` | ★ | `patterns/structural/flyweight/variants/modules.cppm` |
| 76 | 结构型 | Flyweight | `coroutine` | ○ | `patterns/structural/flyweight/variants/coroutine.hpp` |
| 77 | 结构型 | Flyweight | `value_semantics` | ★ | `patterns/structural/flyweight/variants/value_semantics.hpp` |
| 78 | 结构型 | Proxy | `classic` | ★ | `patterns/structural/proxy/variants/classic.hpp` |
| 79 | 结构型 | Proxy | `concepts` | ★ | `patterns/structural/proxy/variants/concepts.hpp` |
| 80 | 结构型 | Proxy | `crtp` | ★ | `patterns/structural/proxy/variants/crtp.hpp` |
| 81 | 结构型 | Proxy | `ranges` | ★ | `patterns/structural/proxy/variants/ranges.hpp` |
| 82 | 结构型 | Proxy | `modules` | ★ | `patterns/structural/proxy/variants/modules.cppm` |
| 83 | 结构型 | Proxy | `coroutine` | ★ | `patterns/structural/proxy/variants/coroutine.hpp` |
| 84 | 结构型 | Proxy | `value_semantics` | ★ | `patterns/structural/proxy/variants/value_semantics.hpp` |
| 85 | 行为型 | Chain of Responsibility | `classic` | ★ | `patterns/behavioral/chain_of_responsibility/variants/classic.hpp` |
| 86 | 行为型 | Chain of Responsibility | `concepts` | ★ | `patterns/behavioral/chain_of_responsibility/variants/concepts.hpp` |
| 87 | 行为型 | Chain of Responsibility | `crtp` | ★ | `patterns/behavioral/chain_of_responsibility/variants/crtp.hpp` |
| 88 | 行为型 | Chain of Responsibility | `ranges` | ★ | `patterns/behavioral/chain_of_responsibility/variants/ranges.hpp` |
| 89 | 行为型 | Chain of Responsibility | `modules` | ★ | `patterns/behavioral/chain_of_responsibility/variants/modules.cppm` |
| 90 | 行为型 | Chain of Responsibility | `coroutine` | ★ | `patterns/behavioral/chain_of_responsibility/variants/coroutine.hpp` |
| 91 | 行为型 | Chain of Responsibility | `value_semantics` | ★ | `patterns/behavioral/chain_of_responsibility/variants/value_semantics.hpp` |
| 92 | 行为型 | Command | `classic` | ★ | `patterns/behavioral/command/variants/classic.hpp` |
| 93 | 行为型 | Command | `concepts` | ★ | `patterns/behavioral/command/variants/concepts.hpp` |
| 94 | 行为型 | Command | `crtp` | ★ | `patterns/behavioral/command/variants/crtp.hpp` |
| 95 | 行为型 | Command | `ranges` | ★ | `patterns/behavioral/command/variants/ranges.hpp` |
| 96 | 行为型 | Command | `modules` | ★ | `patterns/behavioral/command/variants/modules.cppm` |
| 97 | 行为型 | Command | `coroutine` | ★ | `patterns/behavioral/command/variants/coroutine.hpp` |
| 98 | 行为型 | Command | `value_semantics` | ★ | `patterns/behavioral/command/variants/value_semantics.hpp` |
| 99 | 行为型 | Interpreter | `classic` | ★ | `patterns/behavioral/interpreter/variants/classic.hpp` |
| 100 | 行为型 | Interpreter | `concepts` | ★ | `patterns/behavioral/interpreter/variants/concepts.hpp` |
| 101 | 行为型 | Interpreter | `crtp` | ○ | `patterns/behavioral/interpreter/variants/crtp.hpp` |
| 102 | 行为型 | Interpreter | `ranges` | ★ | `patterns/behavioral/interpreter/variants/ranges.hpp` |
| 103 | 行为型 | Interpreter | `modules` | ★ | `patterns/behavioral/interpreter/variants/modules.cppm` |
| 104 | 行为型 | Interpreter | `coroutine` | ○ | `patterns/behavioral/interpreter/variants/coroutine.hpp` |
| 105 | 行为型 | Interpreter | `value_semantics` | ★ | `patterns/behavioral/interpreter/variants/value_semantics.hpp` |
| 106 | 行为型 | Iterator | `classic` | ★ | `patterns/behavioral/iterator/variants/classic.hpp` |
| 107 | 行为型 | Iterator | `concepts` | ★ | `patterns/behavioral/iterator/variants/concepts.hpp` |
| 108 | 行为型 | Iterator | `crtp` | ★ | `patterns/behavioral/iterator/variants/crtp.hpp` |
| 109 | 行为型 | Iterator | `ranges` | ★ | `patterns/behavioral/iterator/variants/ranges.hpp` |
| 110 | 行为型 | Iterator | `modules` | ★ | `patterns/behavioral/iterator/variants/modules.cppm` |
| 111 | 行为型 | Iterator | `coroutine` | ★ | `patterns/behavioral/iterator/variants/coroutine.hpp` |
| 112 | 行为型 | Iterator | `value_semantics` | ★ | `patterns/behavioral/iterator/variants/value_semantics.hpp` |
| 113 | 行为型 | Mediator | `classic` | ★ | `patterns/behavioral/mediator/variants/classic.hpp` |
| 114 | 行为型 | Mediator | `concepts` | ★ | `patterns/behavioral/mediator/variants/concepts.hpp` |
| 115 | 行为型 | Mediator | `crtp` | ★ | `patterns/behavioral/mediator/variants/crtp.hpp` |
| 116 | 行为型 | Mediator | `ranges` | ★ | `patterns/behavioral/mediator/variants/ranges.hpp` |
| 117 | 行为型 | Mediator | `modules` | ★ | `patterns/behavioral/mediator/variants/modules.cppm` |
| 118 | 行为型 | Mediator | `coroutine` | ★ | `patterns/behavioral/mediator/variants/coroutine.hpp` |
| 119 | 行为型 | Mediator | `value_semantics` | ★ | `patterns/behavioral/mediator/variants/value_semantics.hpp` |
| 120 | 行为型 | Memento | `classic` | ★ | `patterns/behavioral/memento/variants/classic.hpp` |
| 121 | 行为型 | Memento | `concepts` | ★ | `patterns/behavioral/memento/variants/concepts.hpp` |
| 122 | 行为型 | Memento | `crtp` | ★ | `patterns/behavioral/memento/variants/crtp.hpp` |
| 123 | 行为型 | Memento | `ranges` | ★ | `patterns/behavioral/memento/variants/ranges.hpp` |
| 124 | 行为型 | Memento | `modules` | ★ | `patterns/behavioral/memento/variants/modules.cppm` |
| 125 | 行为型 | Memento | `coroutine` | ○ | `patterns/behavioral/memento/variants/coroutine.hpp` |
| 126 | 行为型 | Memento | `value_semantics` | ★ | `patterns/behavioral/memento/variants/value_semantics.hpp` |
| 127 | 行为型 | Observer | `classic` | ★ | `patterns/behavioral/observer/variants/classic.hpp` |
| 128 | 行为型 | Observer | `concepts` | ★ | `patterns/behavioral/observer/variants/concepts.hpp` |
| 129 | 行为型 | Observer | `crtp` | ★ | `patterns/behavioral/observer/variants/crtp.hpp` |
| 130 | 行为型 | Observer | `ranges` | ★ | `patterns/behavioral/observer/variants/ranges.hpp` |
| 131 | 行为型 | Observer | `modules` | ★ | `patterns/behavioral/observer/variants/modules.cppm` |
| 132 | 行为型 | Observer | `coroutine` | ★ | `patterns/behavioral/observer/variants/coroutine.hpp` |
| 133 | 行为型 | Observer | `value_semantics` | ★ | `patterns/behavioral/observer/variants/value_semantics.hpp` |
| 134 | 行为型 | State | `classic` | ★ | `patterns/behavioral/state/variants/classic.hpp` |
| 135 | 行为型 | State | `concepts` | ★ | `patterns/behavioral/state/variants/concepts.hpp` |
| 136 | 行为型 | State | `crtp` | ★ | `patterns/behavioral/state/variants/crtp.hpp` |
| 137 | 行为型 | State | `ranges` | ★ | `patterns/behavioral/state/variants/ranges.hpp` |
| 138 | 行为型 | State | `modules` | ★ | `patterns/behavioral/state/variants/modules.cppm` |
| 139 | 行为型 | State | `coroutine` | ★ | `patterns/behavioral/state/variants/coroutine.hpp` |
| 140 | 行为型 | State | `value_semantics` | ★ | `patterns/behavioral/state/variants/value_semantics.hpp` |
| 141 | 行为型 | Strategy | `classic` | ★ | `patterns/behavioral/strategy/variants/classic.hpp` |
| 142 | 行为型 | Strategy | `concepts` | ★ | `patterns/behavioral/strategy/variants/concepts.hpp` |
| 143 | 行为型 | Strategy | `crtp` | ★ | `patterns/behavioral/strategy/variants/crtp.hpp` |
| 144 | 行为型 | Strategy | `ranges` | ★ | `patterns/behavioral/strategy/variants/ranges.hpp` |
| 145 | 行为型 | Strategy | `modules` | ★ | `patterns/behavioral/strategy/variants/modules.cppm` |
| 146 | 行为型 | Strategy | `coroutine` | ★ | `patterns/behavioral/strategy/variants/coroutine.hpp` |
| 147 | 行为型 | Strategy | `value_semantics` | ★ | `patterns/behavioral/strategy/variants/value_semantics.hpp` |
| 148 | 行为型 | Template Method | `classic` | ★ | `patterns/behavioral/template_method/variants/classic.hpp` |
| 149 | 行为型 | Template Method | `concepts` | ★ | `patterns/behavioral/template_method/variants/concepts.hpp` |
| 150 | 行为型 | Template Method | `crtp` | ★ | `patterns/behavioral/template_method/variants/crtp.hpp` |
| 151 | 行为型 | Template Method | `ranges` | ★ | `patterns/behavioral/template_method/variants/ranges.hpp` |
| 152 | 行为型 | Template Method | `modules` | ★ | `patterns/behavioral/template_method/variants/modules.cppm` |
| 153 | 行为型 | Template Method | `coroutine` | ★ | `patterns/behavioral/template_method/variants/coroutine.hpp` |
| 154 | 行为型 | Template Method | `value_semantics` | ★ | `patterns/behavioral/template_method/variants/value_semantics.hpp` |
| 155 | 行为型 | Visitor | `classic` | ★ | `patterns/behavioral/visitor/variants/classic.hpp` |
| 156 | 行为型 | Visitor | `concepts` | ★ | `patterns/behavioral/visitor/variants/concepts.hpp` |
| 157 | 行为型 | Visitor | `crtp` | ○ | `patterns/behavioral/visitor/variants/crtp.hpp` |
| 158 | 行为型 | Visitor | `ranges` | ★ | `patterns/behavioral/visitor/variants/ranges.hpp` |
| 159 | 行为型 | Visitor | `modules` | ★ | `patterns/behavioral/visitor/variants/modules.cppm` |
| 160 | 行为型 | Visitor | `coroutine` | ★ | `patterns/behavioral/visitor/variants/coroutine.hpp` |
| 161 | 行为型 | Visitor | `value_semantics` | ★ | `patterns/behavioral/visitor/variants/value_semantics.hpp` |

**合计 161 个实现单元**；其中 138 个 header-only 可编译单元 + 23 个命名模块接口。
表中 `variants/<v>.hpp` 为规划约定路径的转发头，实现真身位于同模式 `include/cpp23p/patterns/<group>/<id>/variants/<v>.hpp`；`modules.cppm` 为模块接口真身。

```mermaid
flowchart LR
    A["23 模式"] --> B["classic 基线"]
    A --> C["6 类现代变体"]
    C --> D["concepts / crtp / ranges"]
    C --> E["modules / coroutine / value_semantics"]
    B --> F["161 个实现单元"]
    D --> F; E --> F
```

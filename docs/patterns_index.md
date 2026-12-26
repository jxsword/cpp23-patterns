# 模式索引（manifest 驱动）

共 23 个 GoF 模式、161 个实现单元。mermaid 分组图与 plantuml 分类图见下。

```mermaid
flowchart LR
    ROOT["GoF 23 模式"]
    ROOT --> CREATIONAL["创建型"]
    CREATIONAL --> singleton["Singleton"]
    CREATIONAL --> factorymethod["Factory Method"]
    CREATIONAL --> abstractfactory["Abstract Factory"]
    CREATIONAL --> builder["Builder"]
    CREATIONAL --> prototype["Prototype"]
    ROOT --> STRUCTURAL["结构型"]
    STRUCTURAL --> adapter["Adapter"]
    STRUCTURAL --> bridge["Bridge"]
    STRUCTURAL --> composite["Composite"]
    STRUCTURAL --> decorator["Decorator"]
    STRUCTURAL --> facade["Facade"]
    STRUCTURAL --> flyweight["Flyweight"]
    STRUCTURAL --> proxy["Proxy"]
    ROOT --> BEHAVIORAL["行为型"]
    BEHAVIORAL --> chainofresponsibility["Chain of Responsibility"]
    BEHAVIORAL --> command["Command"]
    BEHAVIORAL --> interpreter["Interpreter"]
    BEHAVIORAL --> iterator["Iterator"]
    BEHAVIORAL --> mediator["Mediator"]
    BEHAVIORAL --> memento["Memento"]
    BEHAVIORAL --> observer["Observer"]
    BEHAVIORAL --> state["State"]
    BEHAVIORAL --> strategy["Strategy"]
    BEHAVIORAL --> templatemethod["Template Method"]
    BEHAVIORAL --> visitor["Visitor"]
```

```plantuml
@startuml pattern_index
title 23 模式索引（每组 7 实现单元）
package "创建型" {
  [Singleton] as singleton
  [Factory Method] as factorymethod
  [Abstract Factory] as abstractfactory
  [Builder] as builder
  [Prototype] as prototype
}
package "结构型" {
  [Adapter] as adapter
  [Bridge] as bridge
  [Composite] as composite
  [Decorator] as decorator
  [Facade] as facade
  [Flyweight] as flyweight
  [Proxy] as proxy
}
package "行为型" {
  [Chain of Responsibility] as chainofresponsibility
  [Command] as command
  [Interpreter] as interpreter
  [Iterator] as iterator
  [Mediator] as mediator
  [Memento] as memento
  [Observer] as observer
  [State] as state
  [Strategy] as strategy
  [Template Method] as templatemethod
  [Visitor] as visitor
}
@enduml
```

| 分组 | 模式 | 意图 | 实现数 | 目录 |
|---|---|---|---|---|
| 创建型 | Singleton | 保证一个类仅有一个实例，并提供一个访问它的全局点 | 7 | `patterns/creational/singleton/` |
| 创建型 | Factory Method | 定义创建对象的接口，让子类决定实例化哪一个类 | 7 | `patterns/creational/factory_method/` |
| 创建型 | Abstract Factory | 提供一个创建一系列相关或相互依赖对象的接口，无需指定具体类 | 7 | `patterns/creational/abstract_factory/` |
| 创建型 | Builder | 将一个复杂对象的构建与表示分离，使同样的构建过程可创建不同表示 | 7 | `patterns/creational/builder/` |
| 创建型 | Prototype | 用原型实例指定创建对象的种类，并通过拷贝原型创建新对象 | 7 | `patterns/creational/prototype/` |
| 结构型 | Adapter | 将一个类的接口转换成客户希望的另一个接口 | 7 | `patterns/structural/adapter/` |
| 结构型 | Bridge | 将抽象部分与实现部分分离，使二者可独立变化 | 7 | `patterns/structural/bridge/` |
| 结构型 | Composite | 将对象组合成树形结构以表示部分-整体层次，使客户一致对待单个与组合对象 | 7 | `patterns/structural/composite/` |
| 结构型 | Decorator | 动态地给对象添加额外职责，比生成子类更灵活 | 7 | `patterns/structural/decorator/` |
| 结构型 | Facade | 为子系统中的一组接口提供一个一致的高层界面 | 7 | `patterns/structural/facade/` |
| 结构型 | Flyweight | 运用共享技术有效地支持大量细粒度对象 | 7 | `patterns/structural/flyweight/` |
| 结构型 | Proxy | 为其他对象提供一种代理以控制对这个对象的访问 | 7 | `patterns/structural/proxy/` |
| 行为型 | Chain of Responsibility | 使多个对象都有机会处理请求，避免请求发送者与接收者耦合 | 7 | `patterns/behavioral/chain_of_responsibility/` |
| 行为型 | Command | 将请求封装为对象，从而支持参数化、排队、日志与撤销 | 7 | `patterns/behavioral/command/` |
| 行为型 | Interpreter | 给定语言，定义文法表示与解释器来解释句子 | 7 | `patterns/behavioral/interpreter/` |
| 行为型 | Iterator | 提供一种方法顺序访问聚合对象各元素，而不暴露其内部表示 | 7 | `patterns/behavioral/iterator/` |
| 行为型 | Mediator | 用一个中介对象封装一系列对象交互，使对象不必显式相互引用 | 7 | `patterns/behavioral/mediator/` |
| 行为型 | Memento | 在不破坏封装的前提下捕获对象内部状态，并在之外保存以便恢复 | 7 | `patterns/behavioral/memento/` |
| 行为型 | Observer | 定义对象间一对多依赖，一个对象状态改变时所有依赖者得到通知并自动更新 | 7 | `patterns/behavioral/observer/` |
| 行为型 | State | 允许对象在内部状态改变时改变行为，看起来像修改了类 | 7 | `patterns/behavioral/state/` |
| 行为型 | Strategy | 定义一系列算法，把它们封装起来并使它们可相互替换 | 7 | `patterns/behavioral/strategy/` |
| 行为型 | Template Method | 定义算法骨架，将一些步骤延迟到子类 | 7 | `patterns/behavioral/template_method/` |
| 行为型 | Visitor | 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作 | 7 | `patterns/behavioral/visitor/` |

每个目录含：`manifest.json`、`README.md`、`diagram.puml`、`diagram.mmd`、`include/` 推荐入口、`variants/` 7 个实现、`CMakeLists.txt`。

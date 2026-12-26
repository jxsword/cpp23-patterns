#pragma once
// Prototype — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 用原型实例指定创建对象的种类，并通过拷贝原型创建新对象
// 编译单元: creational/prototype/variants/classic
// 生成自 tools/gen；契约: 命名空间内须提供 inline std::string demo()
#include <algorithm>
#include <cctype>
#include <concepts>
#include <coroutine>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <ranges>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
#include <cpp23p/compat/expected.hpp>
#include <cpp23p/compat/generator.hpp>
#include <cpp23p/compat/flat_map.hpp>
#include <cpp23p/compat/mdspan.hpp>
#include <cpp23p/compat/print.hpp>
#include <cpp23p/util/concepts.hpp>

namespace cpp23p::patterns::creational::prototype::variants::classic {
struct Shape { virtual ~Shape() = default; virtual std::unique_ptr<Shape> clone() const = 0; virtual std::string draw() const = 0; };
struct Circle : Shape {
  int r = 1;
  std::unique_ptr<Shape> clone() const override { return std::make_unique<Circle>(*this); }
  std::string draw() const override { return "circle(" + std::to_string(r) + ")"; }
};
inline std::string demo() {
  Circle proto; proto.r = 7;
  auto copy = proto.clone();
  return "classic prototype " + copy->draw();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::prototype::variants::classic

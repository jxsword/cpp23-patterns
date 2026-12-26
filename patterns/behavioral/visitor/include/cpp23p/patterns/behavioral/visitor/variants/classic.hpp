#pragma once
// Visitor — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作
// 编译单元: behavioral/visitor/variants/classic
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

namespace cpp23p::patterns::behavioral::visitor::variants::classic {
struct Num; struct Text;
struct Visitor { virtual ~Visitor() = default; virtual std::string visit_num(const Num&) const = 0; virtual std::string visit_text(const Text&) const = 0; };
struct Element { virtual ~Element() = default; virtual std::string accept(const Visitor& v) const = 0; };
struct Num : Element { int v; std::string accept(const Visitor& vis) const override { return vis.visit_num(*this); } };
struct Text : Element { std::string s; std::string accept(const Visitor& v) const override { return v.visit_text(*this); } };
struct Print : Visitor {
  std::string visit_num(const Num& n) const override { return "num" + std::to_string(n.v); }
  std::string visit_text(const Text& t) const override { return "text" + t.s; }
};
inline std::string demo() { Num n; n.v = 1; Text t; t.s = "a"; Print p; return "classic visitor " + n.accept(p) + " " + t.accept(p); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::visitor::variants::classic

#pragma once
// Visitor — CRTP 静态多态（零虚函数开销）
// 模式意图: 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作
// 编译单元: behavioral/visitor/variants/crtp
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

namespace cpp23p::patterns::behavioral::visitor::variants::crtp {
template <class D> struct Visitable { std::string accept() const { return static_cast<const D&>(*this).describe(); } };
struct Leaf : Visitable<Leaf> { std::string describe() const { return "crtp-leaf"; } };
inline std::string demo() { return "crtp visitor " + Leaf{}.accept(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::visitor::variants::crtp

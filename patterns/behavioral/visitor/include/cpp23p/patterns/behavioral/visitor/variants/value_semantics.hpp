#pragma once
// Visitor — 值语义 + variant / expected 错误通道
// 模式意图: 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作
// 编译单元: behavioral/visitor/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::visitor::variants::value_semantics {
using Node = std::variant<int, std::string>;
inline std::string visit(const Node& n) {
  return std::visit([](auto&& x) -> std::string { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, int>) return "value-num" + std::to_string(x);
    else return "value-text" + x; }, n);   // variant + visit 取代 accept 双分派
}
inline std::string demo() { return "value_semantics visitor " + value_semantics::visit(Node{23}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::visitor::variants::value_semantics

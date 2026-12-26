#pragma once
// Composite — 值语义 + variant / expected 错误通道
// 模式意图: 将对象组合成树形结构以表示部分-整体层次，使客户一致对待单个与组合对象
// 编译单元: structural/composite/variants/value_semantics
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

namespace cpp23p::patterns::structural::composite::variants::value_semantics {
using Tree = std::variant<std::string, std::vector<std::string>>;
inline std::string draw(const Tree& t) {
  return std::visit([](auto&& x) -> std::string {
    using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) return x;
    else { std::string s = "group("; for (auto& c : x) s += c + " "; return s + ")"; }
  }, t);
}
inline std::string demo() { return "value_semantics composite " + draw(Tree{std::vector<std::string>{"a", "b"}}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::composite::variants::value_semantics

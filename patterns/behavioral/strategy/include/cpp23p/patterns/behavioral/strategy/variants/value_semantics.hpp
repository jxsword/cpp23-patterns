#pragma once
// Strategy — 值语义 + variant / expected 错误通道
// 模式意图: 定义一系列算法，把它们封装起来并使它们可相互替换
// 编译单元: behavioral/strategy/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::strategy::variants::value_semantics {
using Policy = std::variant<std::function<std::string(std::string)>, std::string>;
inline std::string apply_policy(const Policy& p, std::string v) {
  return std::visit([&](auto&& x) -> std::string { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) return x + v; else return x(v); }, p);
}
inline std::string demo() { return "value_semantics strategy " + apply_policy(Policy{std::string("id:")}, "abc"); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::strategy::variants::value_semantics

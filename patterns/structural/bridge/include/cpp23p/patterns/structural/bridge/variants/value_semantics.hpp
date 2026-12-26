#pragma once
// Bridge — 值语义 + variant / expected 错误通道
// 模式意图: 将抽象部分与实现部分分离，使二者可独立变化
// 编译单元: structural/bridge/variants/value_semantics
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

namespace cpp23p::patterns::structural::bridge::variants::value_semantics {
using Backend = std::variant<std::string, int>;
inline std::string draw(const Backend& b) {
  return std::visit([](auto&& x) -> std::string {
    using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) return x + "/circle";
    else return "int" + std::to_string(x) + "/circle";
  }, b);
}
inline std::string demo() { return "value_semantics bridge " + draw(Backend{"vector"}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::bridge::variants::value_semantics

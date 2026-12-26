#pragma once
// State — 值语义 + variant / expected 错误通道
// 模式意图: 允许对象在内部状态改变时改变行为，看起来像修改了类
// 编译单元: behavioral/state/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::state::variants::value_semantics {
using State = std::variant<std::string, int>;
inline State next(const State& s) {
  return std::visit([](auto&& x) -> State { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) return State{1}; else return State{"done"}; }, s);
}
inline std::string demo() {
  auto s = next(State{"new"});
  return "value_semantics state " + std::get<std::string>(next(s));   // variant 编译期穷尽
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::state::variants::value_semantics

#pragma once
// Observer — 值语义 + variant / expected 错误通道
// 模式意图: 定义对象间一对多依赖，一个对象状态改变时所有依赖者得到通知并自动更新
// 编译单元: behavioral/observer/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::observer::variants::value_semantics {
using Event = std::variant<int, std::string>;
struct View { std::string last; void apply(const Event& e) {
  std::visit([&](auto&& x) { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, int>) last = std::to_string(x); else last = x; }, e); } };
inline std::string demo() { View v; v.apply(Event{23}); return "value_semantics observer " + v.last; }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::observer::variants::value_semantics

#pragma once
// Chain of Responsibility — ranges / views 函数式管线
// 模式意图: 使多个对象都有机会处理请求，避免请求发送者与接收者耦合
// 编译单元: behavioral/chain_of_responsibility/variants/ranges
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

namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::ranges {
inline std::string demo() {
  auto caps = std::views::iota(1, 4)
    | std::views::transform([](int c) { return "h" + std::to_string(c); });
  std::string out = "ranges chain";
  for (auto&& h : caps) out += " " + h;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::ranges

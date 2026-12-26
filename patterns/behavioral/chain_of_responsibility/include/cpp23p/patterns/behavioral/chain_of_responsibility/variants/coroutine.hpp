#pragma once
// Chain of Responsibility — coroutines / generator 惰性序列
// 模式意图: 使多个对象都有机会处理请求，避免请求发送者与接收者耦合
// 编译单元: behavioral/chain_of_responsibility/variants/coroutine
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
#include <coroutine>

namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::coroutine {
cpp23p::compat::generator<std::string> pipeline(int lv) {
  co_yield "lead:" + std::to_string(lv);
  if (lv > 1) co_yield "manager:" + std::to_string(lv);
}
inline std::string demo() {
  std::string out = "coroutine chain";
  for (auto&& s : pipeline(3)) out += " " + s;   // 惰性传递请求
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::coroutine

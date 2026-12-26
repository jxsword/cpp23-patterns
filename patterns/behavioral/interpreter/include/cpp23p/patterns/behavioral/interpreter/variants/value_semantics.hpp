#pragma once
// Interpreter — 值语义 + variant / expected 错误通道
// 模式意图: 给定语言，定义文法表示与解释器来解释句子
// 编译单元: behavioral/interpreter/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::interpreter::variants::value_semantics {
using Expr = std::variant<int, std::pair<std::string, int>>;
inline cpp23p::compat::expected<int, std::string> eval(const Expr& e) {
  if (auto p = std::get_if<int>(&e)) return *p;
  auto& [op, v] = std::get<std::pair<std::string, int>>(e);
  if (op == "+") return v;
  return cpp23p::compat::unexpected<std::string>("unknown op");
}
inline std::string demo() {
  auto r = eval(Expr{std::pair<std::string, int>{"+", 7}});
  return "value_semantics interpreter " + (r ? std::to_string(*r) : r.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::interpreter::variants::value_semantics

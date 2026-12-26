#pragma once
// Interpreter — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 给定语言，定义文法表示与解释器来解释句子
// 编译单元: behavioral/interpreter/variants/concepts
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

namespace cpp23p::patterns::behavioral::interpreter::variants::concepts {
template <class E> concept Expression = requires(const E& e) { { e.eval() } -> std::convertible_to<int>; };
struct Num { int v; int eval() const { return v; } };
template <Expression L, Expression R> struct Add { L l; R r; int eval() const { return l.eval() + r.eval(); } };
inline std::string demo() {
  static_assert(Expression<Add<Num, Num>>);
  return "concepts interpreter 2+3=" + std::to_string(Add{Num{2}, Num{3}}.eval());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::interpreter::variants::concepts

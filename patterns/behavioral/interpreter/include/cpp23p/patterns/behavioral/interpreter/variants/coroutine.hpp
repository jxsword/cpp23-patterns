#pragma once
// Interpreter — coroutines / generator 惰性序列
// 模式意图: 给定语言，定义文法表示与解释器来解释句子
// 编译单元: behavioral/interpreter/variants/coroutine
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

namespace cpp23p::patterns::behavioral::interpreter::variants::coroutine {
cpp23p::compat::generator<int> tokenize(const std::vector<int>& ts) { for (int t : ts) co_yield t; }
inline std::string demo() {
  int acc = 0;
  for (int t : tokenize({2, 3, 4})) acc += t;   // 惰性 token 流
  return "coroutine interpreter sum=" + std::to_string(acc);
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::interpreter::variants::coroutine

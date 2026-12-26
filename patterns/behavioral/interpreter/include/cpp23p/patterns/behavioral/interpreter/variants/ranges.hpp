#pragma once
// Interpreter — ranges / views 函数式管线
// 模式意图: 给定语言，定义文法表示与解释器来解释句子
// 编译单元: behavioral/interpreter/variants/ranges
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

namespace cpp23p::patterns::behavioral::interpreter::variants::ranges {
inline std::string demo() {
  auto nums = std::views::iota(1, 4) | std::views::transform([](int x) { return x * 2; });
  int sum = 0; for (int x : nums) sum += x;
  return "ranges interpreter sum=" + std::to_string(sum);
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::interpreter::variants::ranges

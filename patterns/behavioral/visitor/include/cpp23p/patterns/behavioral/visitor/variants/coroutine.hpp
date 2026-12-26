#pragma once
// Visitor — coroutines / generator 惰性序列
// 模式意图: 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作
// 编译单元: behavioral/visitor/variants/coroutine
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

namespace cpp23p::patterns::behavioral::visitor::variants::coroutine {
cpp23p::compat::generator<std::string> walk(const std::vector<std::string>& nodes) { for (auto& n : nodes) co_yield n; }
inline std::string demo() {
  std::string out = "coroutine visitor";
  for (auto&& n : walk({"n1", "n2"})) out += " " + n;   // 惰性结构遍历
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::visitor::variants::coroutine

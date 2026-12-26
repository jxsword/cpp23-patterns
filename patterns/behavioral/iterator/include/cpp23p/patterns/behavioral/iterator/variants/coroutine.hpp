#pragma once
// Iterator — coroutines / generator 惰性序列
// 模式意图: 提供一种方法顺序访问聚合对象各元素，而不暴露其内部表示
// 编译单元: behavioral/iterator/variants/coroutine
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

namespace cpp23p::patterns::behavioral::iterator::variants::coroutine {
cpp23p::compat::generator<int> iterate(const std::vector<int>& v) { for (int x : v) co_yield x; }
inline std::string demo() {
  std::string out = "coroutine iterator";
  for (int x : iterate({6, 7, 8})) out += " " + std::to_string(x);
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::iterator::variants::coroutine

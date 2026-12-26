#pragma once
// Iterator — 值语义 + variant / expected 错误通道
// 模式意图: 提供一种方法顺序访问聚合对象各元素，而不暴露其内部表示
// 编译单元: behavioral/iterator/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::iterator::variants::value_semantics {
inline cpp23p::compat::expected<int, std::string> at(const std::vector<int>& v, std::size_t i) {
  if (i >= v.size()) return cpp23p::compat::unexpected<std::string>("out of range");  // 边界错误进值通道
  return v[i];
}
inline std::string demo() {
  std::vector<int> v{9}; auto r = at(v, 0);
  return "value_semantics iterator " + (r ? std::to_string(*r) : r.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::iterator::variants::value_semantics

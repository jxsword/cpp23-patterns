#pragma once
// Visitor — ranges / views 函数式管线
// 模式意图: 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作
// 编译单元: behavioral/visitor/variants/ranges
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

namespace cpp23p::patterns::behavioral::visitor::variants::ranges {
inline std::string demo() {
  std::vector<std::variant<int, std::string>> elems{1, std::string("a"), 2};
  auto printed = elems | std::views::transform([](auto e) {
    return std::visit([](auto x) -> std::string {
      if constexpr (std::same_as<decltype(x), int>) return "e:" + std::to_string(x);
      else return "e:" + std::string(x);
    }, e);
  });
  std::string out = "ranges visitor";
  for (auto&& s : printed) out += " " + s;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::visitor::variants::ranges

#pragma once
// Memento — ranges / views 函数式管线
// 模式意图: 在不破坏封装的前提下捕获对象内部状态，并在之外保存以便恢复
// 编译单元: behavioral/memento/variants/ranges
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

namespace cpp23p::patterns::behavioral::memento::variants::ranges {
inline std::string demo() {
  std::vector<std::string> hist{"v1", "v2", "v3"};
  auto snaps = hist | std::views::reverse | std::views::take(2);
  std::string out = "ranges memento";
  for (auto&& s : snaps) out += " " + s;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::memento::variants::ranges

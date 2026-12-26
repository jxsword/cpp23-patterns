#pragma once
// State — ranges / views 函数式管线
// 模式意图: 允许对象在内部状态改变时改变行为，看起来像修改了类
// 编译单元: behavioral/state/variants/ranges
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

namespace cpp23p::patterns::behavioral::state::variants::ranges {
inline std::string demo() {
  std::vector<std::string> states{"new", "paid", "done"};
  auto flow = states | std::views::transform([](std::string s) { return "[" + s + "]"; });
  std::string out = "ranges state";
  for (auto&& s : flow) out += " " + s;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::state::variants::ranges

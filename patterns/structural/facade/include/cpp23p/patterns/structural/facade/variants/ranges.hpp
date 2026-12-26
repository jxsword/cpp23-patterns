#pragma once
// Facade — ranges / views 函数式管线
// 模式意图: 为子系统中的一组接口提供一个一致的高层界面
// 编译单元: structural/facade/variants/ranges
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

namespace cpp23p::patterns::structural::facade::variants::ranges {
inline std::string demo() {
  std::vector<std::string> raw{"clip"};   // 用具名左值容器：旧 libstdc++ 的 ranges operator| 不接受右值容器
  auto stages = raw | std::views::transform([](std::string s) { return s + "+stage"; });
  std::string out = "ranges facade";
  for (auto&& s : stages) out += " " + s;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::facade::variants::ranges

#pragma once
// Adapter — coroutines / generator 惰性序列
// 模式意图: 将一个类的接口转换成客户希望的另一个接口
// 编译单元: structural/adapter/variants/coroutine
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

namespace cpp23p::patterns::structural::adapter::variants::coroutine {
cpp23p::compat::generator<std::string> adapt(const std::vector<int>& raw) {
  for (int x : raw) co_yield std::to_string(x);   // 惰性逐条适配
}
inline std::string demo() {
  std::string out = "coroutine adapter";
  for (auto&& s : adapt({4, 5})) out += " " + s;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::adapter::variants::coroutine

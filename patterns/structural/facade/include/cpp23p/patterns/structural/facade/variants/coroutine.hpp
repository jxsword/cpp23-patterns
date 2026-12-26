#pragma once
// Facade — coroutines / generator 惰性序列
// 模式意图: 为子系统中的一组接口提供一个一致的高层界面
// 编译单元: structural/facade/variants/coroutine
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

namespace cpp23p::patterns::structural::facade::variants::coroutine {
cpp23p::compat::generator<std::string> pipeline(std::string f) {
  co_yield "decode:" + f; co_yield "mix:" + f; co_yield "render:" + f;
}
inline std::string demo() {
  std::string out = "coroutine facade";
  for (auto&& s : pipeline("clip")) out += " " + s;   // 惰性步骤编排
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::facade::variants::coroutine

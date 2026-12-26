#pragma once
// Proxy — coroutines / generator 惰性序列
// 模式意图: 为其他对象提供一种代理以控制对这个对象的访问
// 编译单元: structural/proxy/variants/coroutine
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

namespace cpp23p::patterns::structural::proxy::variants::coroutine {
cpp23p::compat::generator<std::string> pages() {
  co_yield "page1"; co_yield "page2";   // 按需拉取，天然虚拟代理
}
inline std::string demo() {
  auto g = pages(); auto it = g.begin();
  return "coroutine proxy first=" + *it;   // 只取第一页，后续页尚未生成
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::proxy::variants::coroutine

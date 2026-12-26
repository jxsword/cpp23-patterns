#pragma once
// Proxy — 值语义 + variant / expected 错误通道
// 模式意图: 为其他对象提供一种代理以控制对这个对象的访问
// 编译单元: structural/proxy/variants/value_semantics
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

namespace cpp23p::patterns::structural::proxy::variants::value_semantics {
struct Doc { std::string body; };
inline cpp23p::compat::expected<Doc, std::string> load(bool allowed) {
  if (!allowed) return cpp23p::compat::unexpected<std::string>("403");  // 保护代理走值+错误通道
  return Doc{"protected-doc"};
}
inline std::string demo() {
  auto d = load(true);
  return "value_semantics proxy " + (d ? d->body : d.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::proxy::variants::value_semantics

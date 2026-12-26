#pragma once
// Chain of Responsibility — 值语义 + variant / expected 错误通道
// 模式意图: 使多个对象都有机会处理请求，避免请求发送者与接收者耦合
// 编译单元: behavioral/chain_of_responsibility/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::value_semantics {
using Step = std::function<cpp23p::compat::expected<std::string, int>(int)>;
inline std::string run(int lv, const std::vector<Step>& steps) {
  for (auto& s : steps) { auto r = s(lv); if (r) return "value_semantics chain " + *r; }
  return "value_semantics chain rejected";
}
inline std::string demo() {
  return run(2, {[](int x) -> cpp23p::compat::expected<std::string, int> { if (x <= 1) return std::string("lead"); return cpp23p::compat::unexpected<int>(x); }});
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::value_semantics

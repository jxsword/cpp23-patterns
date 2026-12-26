#pragma once
// Facade — 值语义 + variant / expected 错误通道
// 模式意图: 为子系统中的一组接口提供一个一致的高层界面
// 编译单元: structural/facade/variants/value_semantics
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

namespace cpp23p::patterns::structural::facade::variants::value_semantics {
struct PlayResult { std::string state; int steps; };
inline cpp23p::compat::expected<PlayResult, std::string> play(std::string f) {
  if (f.empty()) return cpp23p::compat::unexpected<std::string>("empty file");
  return PlayResult{"played:" + f, 3};
}
inline std::string demo() {
  auto r = play("clip");
  return "value_semantics facade " + (r ? r->state + " steps=" + std::to_string(r->steps) : r.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::facade::variants::value_semantics

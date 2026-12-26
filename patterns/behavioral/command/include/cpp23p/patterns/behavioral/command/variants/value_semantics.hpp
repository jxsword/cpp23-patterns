#pragma once
// Command — 值语义 + variant / expected 错误通道
// 模式意图: 将请求封装为对象，从而支持参数化、排队、日志与撤销
// 编译单元: behavioral/command/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::command::variants::value_semantics {
using Cmd = std::variant<std::string, int>;
inline std::string apply(std::string buf, const std::vector<Cmd>& cmds) {
  for (auto& c : cmds) std::visit([&](auto&& x) { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) buf += x; else buf.resize(x); }, c);
  return buf;   // 命令即值，可做日志/重放
}
inline std::string demo() { return "value_semantics command " + apply("", {Cmd{"value"}, Cmd{2}}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::command::variants::value_semantics

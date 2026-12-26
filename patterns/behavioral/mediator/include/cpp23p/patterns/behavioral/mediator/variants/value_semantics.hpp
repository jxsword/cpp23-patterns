#pragma once
// Mediator — 值语义 + variant / expected 错误通道
// 模式意图: 用一个中介对象封装一系列对象交互，使对象不必显式相互引用
// 编译单元: behavioral/mediator/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::mediator::variants::value_semantics {
struct Envelope { std::string from, body; };
using Route = cpp23p::compat::expected<Envelope, std::string>;
inline Route route(Envelope e) { if (e.body.empty()) return cpp23p::compat::unexpected<std::string>("empty"); return e; }
inline std::string demo() {
  auto r = route(Envelope{"value", "hi"});
  return "value_semantics mediator " + (r ? r->from + ":" + r->body : r.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::mediator::variants::value_semantics

#pragma once
// Chain of Responsibility — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 使多个对象都有机会处理请求，避免请求发送者与接收者耦合
// 编译单元: behavioral/chain_of_responsibility/variants/concepts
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

namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::concepts {
template <class H> concept HandlerLike = requires(const H& h, int lv) { { h.handle(lv) } -> std::convertible_to<std::string>; };
struct Lead { std::string handle(int lv) const { return lv <= 1 ? "lead" : "pass"; } };
template <HandlerLike... Hs> std::string run(int lv, Hs... hs) {
  std::string out = "concepts chain";
  ((out += " " + hs.handle(lv)), ...);
  return out;
}
inline std::string demo() { static_assert(HandlerLike<Lead>); return run(1, Lead{}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::concepts

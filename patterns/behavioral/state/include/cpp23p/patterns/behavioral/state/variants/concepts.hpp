#pragma once
// State — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 允许对象在内部状态改变时改变行为，看起来像修改了类
// 编译单元: behavioral/state/variants/concepts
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

namespace cpp23p::patterns::behavioral::state::variants::concepts {
template <class S> concept StateLike = requires(const S& s) { { s.label() } -> std::convertible_to<std::string>; { s.next() } -> std::convertible_to<std::string>; };
struct Paid { std::string label() const { return "paid"; } std::string next() const { return "shipped"; } };
template <StateLike S> std::string tick(S s) { return s.label() + "->" + s.next(); }
inline std::string demo() { static_assert(StateLike<Paid>); return "concepts state " + tick(Paid{}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::state::variants::concepts

#pragma once
// Mediator — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 用一个中介对象封装一系列对象交互，使对象不必显式相互引用
// 编译单元: behavioral/mediator/variants/concepts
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

namespace cpp23p::patterns::behavioral::mediator::variants::concepts {
template <class M> concept MediatorLike = requires(M m, std::string s) { { m.route(s, s) } -> std::same_as<void>; };
struct Bus { std::vector<std::string> log; void route(std::string who, std::string msg) { log.push_back(who + ":" + msg); } };
template <MediatorLike M> struct Peer { M& bus; std::string name; void say(std::string s) { bus.route(name, s); } };
inline std::string demo() { static_assert(MediatorLike<Bus>); Bus b; Peer<Bus> p{b, "concepts"}; p.say("hi"); return "concepts mediator " + b.log.front(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::mediator::variants::concepts

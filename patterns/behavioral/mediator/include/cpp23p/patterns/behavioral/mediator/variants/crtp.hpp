#pragma once
// Mediator — CRTP 静态多态（零虚函数开销）
// 模式意图: 用一个中介对象封装一系列对象交互，使对象不必显式相互引用
// 编译单元: behavioral/mediator/variants/crtp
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

namespace cpp23p::patterns::behavioral::mediator::variants::crtp {
template <class D> struct PeerBase {
  std::string say(std::string s) { return static_cast<D&>(*this).relay(s); }
};
struct Room : PeerBase<Room> { std::string relay(std::string s) { return "crtp-room:" + s; } };
inline std::string demo() { return "crtp mediator " + Room{}.say("hi"); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::mediator::variants::crtp

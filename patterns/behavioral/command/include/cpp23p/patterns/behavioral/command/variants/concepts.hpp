#pragma once
// Command — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 将请求封装为对象，从而支持参数化、排队、日志与撤销
// 编译单元: behavioral/command/variants/concepts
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

namespace cpp23p::patterns::behavioral::command::variants::concepts {
template <class C> concept CommandLike = requires(C c) { { c.execute() } -> std::same_as<void>; { c.undo() } -> std::same_as<void>; };
struct Append {
  std::string& target; std::string s;
  void execute() { target += s; } void undo() { target.resize(target.size() - s.size()); }
};
template <CommandLike C> void replay(C& c) { c.execute(); c.undo(); c.execute(); }
inline std::string demo() { static_assert(CommandLike<Append>); std::string t; Append a{t, "concepts"}; replay(a); return "concepts command " + t; }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::command::variants::concepts

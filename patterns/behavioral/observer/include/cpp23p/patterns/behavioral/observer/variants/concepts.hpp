#pragma once
// Observer — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 定义对象间一对多依赖，一个对象状态改变时所有依赖者得到通知并自动更新
// 编译单元: behavioral/observer/variants/concepts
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

namespace cpp23p::patterns::behavioral::observer::variants::concepts {
template <class O> concept ObserverLike = requires(O o, int t) { { o.on_next(t) } -> std::same_as<void>; };
template <ObserverLike... Os> struct Subject {
  std::tuple<Os...> subs;
  void emit(int t) { std::apply([t](auto&... o) { (o.on_next(t), ...); }, subs); }
};
struct Log { std::string last; void on_next(int t) { last = std::to_string(t); } };
inline std::string demo() {
  static_assert(ObserverLike<Log>);
  Subject<Log, Log> s{}; s.emit(7);
  return "concepts observer " + std::get<0>(s.subs).last;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::observer::variants::concepts

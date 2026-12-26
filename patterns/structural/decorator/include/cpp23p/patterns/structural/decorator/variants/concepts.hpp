#pragma once
// Decorator — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 动态地给对象添加额外职责，比生成子类更灵活
// 编译单元: structural/decorator/variants/concepts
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

namespace cpp23p::patterns::structural::decorator::variants::concepts {
template <class T> concept StreamLike = requires(const T& t, std::string_view s) { { t.write(s) } -> std::same_as<std::string>; };
struct Plain { std::string write(std::string_view s) const { return std::string(s); } };
template <StreamLike Inner> struct Quoted {
  Inner inner;
  std::string write(std::string_view s) const { return "\"" + inner.write(s) + "\""; }
};
template <StreamLike T> std::string apply(const T& t) { return t.write("concepts"); }
inline std::string demo() {
  static_assert(StreamLike<Quoted<Plain>>);
  return "concepts decorator " + apply(Quoted<Quoted<Plain>>{});
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::decorator::variants::concepts

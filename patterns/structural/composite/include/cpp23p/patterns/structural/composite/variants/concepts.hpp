#pragma once
// Composite — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 将对象组合成树形结构以表示部分-整体层次，使客户一致对待单个与组合对象
// 编译单元: structural/composite/variants/concepts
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

namespace cpp23p::patterns::structural::composite::variants::concepts {
template <class T> concept Drawable = requires(const T& t) { { t.draw() } -> std::convertible_to<std::string>; };
struct Dot { std::string draw() const { return "dot"; } };
template <Drawable... Ts> struct Group {
  std::tuple<Ts...> parts;
  std::string draw() const { return std::apply([](auto&... p) { return std::string("group(") + ((p.draw() + " ") + ...) + ")"; }, parts); }
};
inline std::string demo() { static_assert(Drawable<Dot>); return "concepts composite " + Group<Dot, Dot>{}.draw(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::composite::variants::concepts

#pragma once
// Visitor — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作
// 编译单元: behavioral/visitor/variants/concepts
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

namespace cpp23p::patterns::behavioral::visitor::variants::concepts {
template <class V, class T>
concept VisitorForOne = requires(const V& v, const T& t) { { v(t) } -> std::convertible_to<std::string>; };
template <class V, class... Ts> concept VisitorFor = (VisitorForOne<V, Ts> && ...);
struct Print {
  std::string operator()(int i) const { return "int" + std::to_string(i); }
  std::string operator()(const std::string& s) const { return "str" + s; }
};
inline std::string demo() {
  static_assert(VisitorFor<Print, int, std::string>);
  std::variant<int, std::string> v{"concepts"};
  return "concepts visitor " + std::visit(Print{}, v);   // 编译期双分派
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::visitor::variants::concepts

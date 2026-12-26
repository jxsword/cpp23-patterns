#pragma once
// Prototype — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 用原型实例指定创建对象的种类，并通过拷贝原型创建新对象
// 编译单元: creational/prototype/variants/concepts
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

namespace cpp23p::patterns::creational::prototype::variants::concepts {
template <class T> concept Clonable = requires(const T& t) {
  { t.clone() } -> std::same_as<T>;
  { t.draw() } -> std::convertible_to<std::string>;
};
struct Square { int side = 2; Square clone() const { return *this; } std::string draw() const { return "square(" + std::to_string(side) + ")"; } };
template <Clonable T> T duplicate(const T& t) { return t.clone(); }
inline std::string demo() { static_assert(Clonable<Square>); return "concepts prototype " + duplicate(Square{9}).draw(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::prototype::variants::concepts

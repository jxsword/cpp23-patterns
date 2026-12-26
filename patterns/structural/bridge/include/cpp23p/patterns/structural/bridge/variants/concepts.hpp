#pragma once
// Bridge — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 将抽象部分与实现部分分离，使二者可独立变化
// 编译单元: structural/bridge/variants/concepts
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

namespace cpp23p::patterns::structural::bridge::variants::concepts {
template <class R> concept RendererLike = requires(const R& r) { { r.circle() } -> std::convertible_to<std::string>; };
struct Vector { std::string circle() const { return "vector"; } };
struct Raster { std::string circle() const { return "raster"; } };
template <RendererLike R> struct Shape {
  R r;
  std::string draw() const { return "shape/" + r.circle(); }
};
inline std::string demo() {
  static_assert(RendererLike<Vector>);
  return "concepts bridge " + Shape<Vector>{}.draw() + " " + Shape<Raster>{}.draw();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::bridge::variants::concepts

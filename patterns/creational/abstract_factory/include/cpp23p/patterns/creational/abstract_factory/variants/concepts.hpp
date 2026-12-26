#pragma once
// Abstract Factory — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 提供一个创建一系列相关或相互依赖对象的接口，无需指定具体类
// 编译单元: creational/abstract_factory/variants/concepts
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

namespace cpp23p::patterns::creational::abstract_factory::variants::concepts {
template <class F> concept ThemeKit = requires(const F& f) {
  { f.button() } -> std::convertible_to<std::string>;
  { f.checkbox() } -> std::convertible_to<std::string>;
  { f.name() } -> std::convertible_to<std::string>;
};
struct LightKit {
  std::string button() const { return "light-btn"; }
  std::string checkbox() const { return "light-box"; }
  std::string name() const { return "light"; }
};
template <ThemeKit K> std::string render(K k) { return k.name() + ":" + k.button() + "+" + k.checkbox(); }
inline std::string demo() { static_assert(ThemeKit<LightKit>); return "concepts abstract_factory " + render(LightKit{}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::abstract_factory::variants::concepts

#pragma once
// Factory Method — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 定义创建对象的接口，让子类决定实例化哪一个类
// 编译单元: creational/factory_method/variants/concepts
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

namespace cpp23p::patterns::creational::factory_method::variants::concepts {
template <class T> concept ButtonLike = requires(const T& t) { { t.render() } -> std::convertible_to<std::string>; };
template <class F> struct Dialog {
  F make;
  std::string render() const {
    static_assert(ButtonLike<decltype(make())>);
    return make().render();
  }
};
struct WinButton { std::string render() const { return "win"; } };
struct MacButton { std::string render() const { return "mac"; } };
struct WinMaker { WinButton operator()() const { return {}; } };
inline std::string demo() {
  Dialog<WinMaker> d{WinMaker{}};
  static_assert(ButtonLike<MacButton>);
  return "concepts factory_method " + d.render();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::factory_method::variants::concepts

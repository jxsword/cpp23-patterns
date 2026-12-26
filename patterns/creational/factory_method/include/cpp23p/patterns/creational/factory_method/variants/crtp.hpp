#pragma once
// Factory Method — CRTP 静态多态（零虚函数开销）
// 模式意图: 定义创建对象的接口，让子类决定实例化哪一个类
// 编译单元: creational/factory_method/variants/crtp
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

namespace cpp23p::patterns::creational::factory_method::variants::crtp {
template <class Derived> struct Dialog {
  auto make() const { return static_cast<const Derived*>(this)->create_button(); }
  std::string render() const { return make().render(); }
};
struct WinDialog : Dialog<WinDialog> {
  struct Btn { std::string render() const { return "win"; } };
  Btn create_button() const { return {}; }
};
inline std::string demo() { return "crtp factory_method " + WinDialog{}.render(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::factory_method::variants::crtp

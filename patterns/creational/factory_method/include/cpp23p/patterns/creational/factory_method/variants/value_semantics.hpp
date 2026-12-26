#pragma once
// Factory Method — 值语义 + variant / expected 错误通道
// 模式意图: 定义创建对象的接口，让子类决定实例化哪一个类
// 编译单元: creational/factory_method/variants/value_semantics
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

namespace cpp23p::patterns::creational::factory_method::variants::value_semantics {
struct Button { std::string name; std::string render() const { return name; } };
using MakeResult = cpp23p::compat::expected<Button, std::string>;
inline MakeResult make_button(std::string_view os) {
  if (os == "win") return Button{"win-button"};
  if (os == "mac") return Button{"mac-button"};
  return cpp23p::compat::unexpected<std::string>("unknown os");
}
inline std::string demo() {
  auto b = make_button("win");
  return "value_semantics factory_method " + (b ? b->render() : b.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::factory_method::variants::value_semantics

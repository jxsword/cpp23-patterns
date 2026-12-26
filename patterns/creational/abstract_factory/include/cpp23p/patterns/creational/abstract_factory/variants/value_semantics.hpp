#pragma once
// Abstract Factory — 值语义 + variant / expected 错误通道
// 模式意图: 提供一个创建一系列相关或相互依赖对象的接口，无需指定具体类
// 编译单元: creational/abstract_factory/variants/value_semantics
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

namespace cpp23p::patterns::creational::abstract_factory::variants::value_semantics {
struct Kit { std::string button, checkbox; };
using KitResult = cpp23p::compat::expected<Kit, std::string>;
inline KitResult make_kit(std::string_view theme) {
  if (theme == "light") return Kit{"light-btn", "light-box"};
  if (theme == "dark") return Kit{"dark-btn", "dark-box"};
  return cpp23p::compat::unexpected<std::string>("unknown theme");
}
inline std::string demo() {
  auto k = make_kit("dark");
  return "value_semantics abstract_factory " + (k ? k->button + "+" + k->checkbox : k.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::abstract_factory::variants::value_semantics

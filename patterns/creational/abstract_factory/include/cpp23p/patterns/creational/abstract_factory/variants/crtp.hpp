#pragma once
// Abstract Factory — CRTP 静态多态（零虚函数开销）
// 模式意图: 提供一个创建一系列相关或相互依赖对象的接口，无需指定具体类
// 编译单元: creational/abstract_factory/variants/crtp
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

namespace cpp23p::patterns::creational::abstract_factory::variants::crtp {
template <class Derived> struct Kit {
  std::string describe() const {
    const auto& d = static_cast<const Derived&>(*this);
    return d.name() + ":" + d.button() + "+" + d.checkbox();
  }
};
struct DarkKit : Kit<DarkKit> {
  std::string name() const { return "dark"; }
  std::string button() const { return "dark-btn"; }
  std::string checkbox() const { return "dark-box"; }
};
inline std::string demo() { return "crtp abstract_factory " + DarkKit{}.describe(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::abstract_factory::variants::crtp

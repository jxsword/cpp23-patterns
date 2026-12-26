#pragma once
// Decorator — CRTP 静态多态（零虚函数开销）
// 模式意图: 动态地给对象添加额外职责，比生成子类更灵活
// 编译单元: structural/decorator/variants/crtp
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

namespace cpp23p::patterns::structural::decorator::variants::crtp {
template <class D> struct Deco {
  std::string wrap(std::string_view s) const { return static_cast<const D&>(*this).decorate(s); }
};
struct Stars : Deco<Stars> { std::string decorate(std::string_view s) const { return "*" + std::string(s) + "*"; } };
inline std::string demo() { return "crtp decorator " + Stars{}.wrap("hi"); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::decorator::variants::crtp

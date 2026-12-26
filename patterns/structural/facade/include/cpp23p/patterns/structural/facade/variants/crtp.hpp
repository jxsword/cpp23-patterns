#pragma once
// Facade — CRTP 静态多态（零虚函数开销）
// 模式意图: 为子系统中的一组接口提供一个一致的高层界面
// 编译单元: structural/facade/variants/crtp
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

namespace cpp23p::patterns::structural::facade::variants::crtp {
template <class D> struct FacadeBase {
  std::string run(std::string in) const { return static_cast<const D&>(*this).pipeline(in); }
};
struct Player : FacadeBase<Player> { std::string pipeline(std::string s) const { return "crtp-" + s; } };
inline std::string demo() { return "crtp facade " + Player{}.run("clip"); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::facade::variants::crtp

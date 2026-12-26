#pragma once
// Facade — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 为子系统中的一组接口提供一个一致的高层界面
// 编译单元: structural/facade/variants/concepts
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

namespace cpp23p::patterns::structural::facade::variants::concepts {
template <class T> concept Decodable = requires(T t, std::string f) { { t.open(f) } -> std::convertible_to<std::string>; };
struct Decoder { std::string open(std::string f) const { return "concepts:" + f; } };
struct Player { Decoder d; std::string play(std::string f) const { static_assert(Decodable<Decoder>); return d.open(f); } };
inline std::string demo() { return "concepts facade " + Player{}.play("clip"); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::facade::variants::concepts

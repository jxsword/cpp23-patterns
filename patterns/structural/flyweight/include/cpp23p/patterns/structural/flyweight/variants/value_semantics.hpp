#pragma once
// Flyweight — 值语义 + variant / expected 错误通道
// 模式意图: 运用共享技术有效地支持大量细粒度对象
// 编译单元: structural/flyweight/variants/value_semantics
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

namespace cpp23p::patterns::structural::flyweight::variants::value_semantics {
using GlyphKey = std::variant<char, int>;
inline std::string render(const GlyphKey& k, char ext) {
  return std::visit([ext](auto x) -> std::string {
    if constexpr (std::same_as<decltype(x), char>) return std::string("glyph:") + x + ext;
    else return "glyph:" + std::to_string(x) + ext;
  }, k);
}
inline std::string demo() {
  std::map<char, GlyphKey> interned{{'a', GlyphKey{'a'}}};   // 内部状态即值，无虚对象
  return "value_semantics flyweight pool=" + std::to_string(interned.size()) + " " + render(interned.at('a'), 'x');
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::flyweight::variants::value_semantics

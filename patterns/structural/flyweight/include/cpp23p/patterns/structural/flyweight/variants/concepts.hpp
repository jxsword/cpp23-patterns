#pragma once
// Flyweight — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 运用共享技术有效地支持大量细粒度对象
// 编译单元: structural/flyweight/variants/concepts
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

namespace cpp23p::patterns::structural::flyweight::variants::concepts {
template <class T> concept GlyphLike = requires(const T& t, char c) { { t.render(c) } -> std::convertible_to<std::string>; };
struct Glyph { char intrinsic; std::string render(char c) const { return std::string(1, intrinsic) + ":" + c; } };
template <GlyphLike G> class Pool {
public: const G& get(char c) { auto [it, _] = pool_.emplace(c, G{c}); return it->second; }
private: std::map<char, G> pool_;
};
inline std::string demo() { static_assert(GlyphLike<Glyph>); Pool<Glyph> p; return "concepts flyweight " + p.get('Z').render('q'); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::flyweight::variants::concepts

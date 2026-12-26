#pragma once
// Flyweight — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 运用共享技术有效地支持大量细粒度对象
// 编译单元: structural/flyweight/variants/classic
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

namespace cpp23p::patterns::structural::flyweight::variants::classic {
struct Glyph { virtual ~Glyph() = default; virtual std::string render(char c) const = 0; };
struct SharedGlyph : Glyph {
  explicit SharedGlyph(char c) : intrinsic(c) {}
  char intrinsic; std::string render(char c) const override { return std::string(1, intrinsic) + "@" + c; }
};
class GlyphFactory {
public: std::shared_ptr<Glyph> get(char c) {
  if (!pool_.count(c)) pool_[c] = std::make_shared<SharedGlyph>(c);
  return pool_[c]; }
  std::size_t size() const { return pool_.size(); }
private: std::map<char, std::shared_ptr<Glyph>> pool_;
};
inline std::string demo() {
  GlyphFactory f;
  auto a = f.get('A'); auto b = f.get('A');
  return "classic flyweight " + a->render('x') + " shared=" + (a == b ? "yes" : "no");
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::flyweight::variants::classic

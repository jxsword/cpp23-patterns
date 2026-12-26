#pragma once
// Decorator — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 动态地给对象添加额外职责，比生成子类更灵活
// 编译单元: structural/decorator/variants/classic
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

namespace cpp23p::patterns::structural::decorator::variants::classic {
struct Stream { virtual ~Stream() = default; virtual std::string write(std::string_view s) const = 0; };
struct Plain : Stream { std::string write(std::string_view s) const override { return std::string(s); } };
class Decorator : public Stream {
public: explicit Decorator(std::unique_ptr<Stream> s) : inner_(std::move(s)) {}
protected: std::unique_ptr<Stream> inner_;
};
struct Upper : Decorator { using Decorator::Decorator;
  std::string write(std::string_view s) const override {
    auto r = inner_->write(s); for (auto& c : r) c = char(std::toupper(static_cast<unsigned char>(c))); return r; }
};
struct Bracket : Decorator { using Decorator::Decorator;
  std::string write(std::string_view s) const override { return "[" + inner_->write(s) + "]"; }
};
inline std::string demo() {
  auto s = std::make_unique<Bracket>(std::make_unique<Upper>(std::make_unique<Plain>()));
  return "classic decorator " + s->write("hi");
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::decorator::variants::classic

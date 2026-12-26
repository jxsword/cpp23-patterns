#pragma once
// Strategy — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 定义一系列算法，把它们封装起来并使它们可相互替换
// 编译单元: behavioral/strategy/variants/classic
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

namespace cpp23p::patterns::behavioral::strategy::variants::classic {
struct Strategy { virtual ~Strategy() = default; virtual std::string apply(std::string s) const = 0; };
struct Upper : Strategy { std::string apply(std::string s) const override { for (auto& c : s) c = char(std::toupper(static_cast<unsigned char>(c))); return s; } };
struct Reverse : Strategy { std::string apply(std::string s) const override { std::reverse(s.begin(), s.end()); return s; } };
struct Context { std::unique_ptr<Strategy> s; std::string run(std::string v) const { return s->apply(std::move(v)); } };
inline std::string demo() {
  Context c{std::make_unique<Reverse>()};
  return "classic strategy " + c.run("abc");
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::strategy::variants::classic

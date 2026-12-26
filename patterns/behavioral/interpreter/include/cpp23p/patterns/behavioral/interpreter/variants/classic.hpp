#pragma once
// Interpreter — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 给定语言，定义文法表示与解释器来解释句子
// 编译单元: behavioral/interpreter/variants/classic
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

namespace cpp23p::patterns::behavioral::interpreter::variants::classic {
struct Expr { virtual ~Expr() = default; virtual int eval() const = 0; };
struct Num : Expr { explicit Num(int x) : v(x) {} int v; int eval() const override { return v; } };
struct Add : Expr {
  std::unique_ptr<Expr> l, r;
  int eval() const override { return l->eval() + r->eval(); }
};
inline std::string demo() {
  auto e = std::make_unique<Add>(); e->l = std::make_unique<Num>(2); e->r = std::make_unique<Num>(3);
  return "classic interpreter 2+3=" + std::to_string(e->eval());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::interpreter::variants::classic

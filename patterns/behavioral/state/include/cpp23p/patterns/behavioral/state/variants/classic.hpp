#pragma once
// State — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 允许对象在内部状态改变时改变行为，看起来像修改了类
// 编译单元: behavioral/state/variants/classic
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

namespace cpp23p::patterns::behavioral::state::variants::classic {
struct Order;
struct State { virtual ~State() = default; virtual std::string next(Order&) const = 0; };
struct Order {
  std::unique_ptr<State> s;
  std::string label() const { return tag; }
  std::string tag = "new";
  void advance() { if (s) tag = s->next(*this); }
};
struct Paid : State { std::string next(Order&) const override { return "paid"; } };
inline std::string demo() {
  Order o; o.s = std::make_unique<Paid>(); o.advance();
  return "classic state " + o.label();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::state::variants::classic

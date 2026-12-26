#pragma once
// Chain of Responsibility — CRTP 静态多态（零虚函数开销）
// 模式意图: 使多个对象都有机会处理请求，避免请求发送者与接收者耦合
// 编译单元: behavioral/chain_of_responsibility/variants/crtp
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

namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::crtp {
template <class D, class Next> struct HandlerBase {
  Next next;
  std::string handle(int lv) const { return static_cast<const D&>(*this).try_handle(lv, next); }
};
struct Lead : HandlerBase<Lead, int> {
  std::string try_handle(int lv, int) const { return lv <= 1 ? "crtp-lead" : "crtp-pass"; }
};
inline std::string demo() { return "crtp chain " + Lead{}.handle(1); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::crtp

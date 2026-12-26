#pragma once
// Command — CRTP 静态多态（零虚函数开销）
// 模式意图: 将请求封装为对象，从而支持参数化、排队、日志与撤销
// 编译单元: behavioral/command/variants/crtp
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

namespace cpp23p::patterns::behavioral::command::variants::crtp {
template <class D> struct CommandBase {
  void run() { static_cast<D&>(*this).do_execute(); }
  void revert() { static_cast<D&>(*this).do_undo(); }
};
struct Write : CommandBase<Write> { std::string buf; void do_execute() { buf += "crtp"; } void do_undo() { buf.clear(); } };
inline std::string demo() { Write w; w.run(); w.revert(); w.run(); return "crtp command " + w.buf; }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::command::variants::crtp

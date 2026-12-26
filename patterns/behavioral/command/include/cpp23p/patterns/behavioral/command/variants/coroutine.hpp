#pragma once
// Command — coroutines / generator 惰性序列
// 模式意图: 将请求封装为对象，从而支持参数化、排队、日志与撤销
// 编译单元: behavioral/command/variants/coroutine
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
#include <coroutine>

namespace cpp23p::patterns::behavioral::command::variants::coroutine {
cpp23p::compat::generator<std::string> command_queue() {
  co_yield "open"; co_yield "type"; co_yield "save";   // 惰性取出待执行命令
}
inline std::string demo() {
  std::string log = "coroutine command";
  for (auto&& c : command_queue()) log += " " + c;
  return log;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::command::variants::coroutine

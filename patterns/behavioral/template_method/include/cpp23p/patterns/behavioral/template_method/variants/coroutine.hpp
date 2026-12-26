#pragma once
// Template Method — coroutines / generator 惰性序列
// 模式意图: 定义算法骨架，将一些步骤延迟到子类
// 编译单元: behavioral/template_method/variants/coroutine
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

namespace cpp23p::patterns::behavioral::template_method::variants::coroutine {
cpp23p::compat::generator<std::string> skeleton() { co_yield "open"; co_yield "parse"; co_yield "close"; }
inline std::string demo() {
  std::string out = "coroutine template_method";
  for (auto&& s : skeleton()) out += "/" + s;   // 惰性固定骨架
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::template_method::variants::coroutine

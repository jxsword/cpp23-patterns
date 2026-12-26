#pragma once
// Builder — coroutines / generator 惰性序列
// 模式意图: 将一个复杂对象的构建与表示分离，使同样的构建过程可创建不同表示
// 编译单元: creational/builder/variants/coroutine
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

namespace cpp23p::patterns::creational::builder::variants::coroutine {
cpp23p::compat::generator<std::string> steps() {
  co_yield "method=POST"; co_yield "url=/api"; co_yield "body={}";
}
inline std::string demo() {
  std::string req = "coroutine builder";
  for (auto&& s : steps()) req += " " + s;   // 惰性分步构造
  return req;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::builder::variants::coroutine

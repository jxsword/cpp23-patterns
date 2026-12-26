#pragma once
// Builder — 值语义 + variant / expected 错误通道
// 模式意图: 将一个复杂对象的构建与表示分离，使同样的构建过程可创建不同表示
// 编译单元: creational/builder/variants/value_semantics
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

namespace cpp23p::patterns::creational::builder::variants::value_semantics {
struct Request { std::string method, url, body; };
inline cpp23p::compat::expected<Request, std::string> build(Request r) {
  if (r.url.empty()) return cpp23p::compat::unexpected<std::string>("url required");
  return r;   // 返回不可变值，错误进 expected 通道
}
inline std::string demo() {
  auto r = build(Request{"POST", "/api", "{}"});
  return "value_semantics builder " + (r ? r->method + " " + r->url : r.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::builder::variants::value_semantics

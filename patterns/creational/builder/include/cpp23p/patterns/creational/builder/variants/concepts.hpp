#pragma once
// Builder — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 将一个复杂对象的构建与表示分离，使同样的构建过程可创建不同表示
// 编译单元: creational/builder/variants/concepts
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

namespace cpp23p::patterns::creational::builder::variants::concepts {
template <class B> concept Buildable = requires(B& b, std::string s) {
  { b.with(s) } -> std::same_as<B&>;
  { b.build() } -> std::convertible_to<std::string>;
};
struct Request {
  std::string method = "GET", url = "/", body;
  Request& with(std::string m) { method = std::move(m); return *this; }
  std::string build() const { return method + " " + url; }
};
template <Buildable B> std::string finish(B& b) { return b.build(); }
inline std::string demo() {
  static_assert(Buildable<Request>);
  Request r; r.with("PUT");
  return "concepts builder " + finish(r);
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::builder::variants::concepts

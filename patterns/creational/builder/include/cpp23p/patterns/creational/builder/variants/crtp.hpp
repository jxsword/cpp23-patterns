#pragma once
// Builder — CRTP 静态多态（零虚函数开销）
// 模式意图: 将一个复杂对象的构建与表示分离，使同样的构建过程可创建不同表示
// 编译单元: creational/builder/variants/crtp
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

namespace cpp23p::patterns::creational::builder::variants::crtp {
template <class D> struct BuilderBase {
  D& method(std::string m) { self().m_ = std::move(m); return self(); }
  D& url(std::string u) { self().u_ = std::move(u); return self(); }
  std::string build() const { return self().m_ + " " + self().u_; }
  D& self() { return static_cast<D&>(*this); }
  const D& self() const { return static_cast<const D&>(*this); }
  std::string m_ = "GET", u_ = "/";
};
struct ReqBuilder : BuilderBase<ReqBuilder> {};
inline std::string demo() {
  return "crtp builder " + ReqBuilder{}.method("PATCH").url("/v2").build();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::builder::variants::crtp

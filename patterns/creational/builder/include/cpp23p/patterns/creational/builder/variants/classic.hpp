#pragma once
// Builder — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 将一个复杂对象的构建与表示分离，使同样的构建过程可创建不同表示
// 编译单元: creational/builder/variants/classic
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

namespace cpp23p::patterns::creational::builder::variants::classic {
struct Request { std::string method, url, body, headers; };
class RequestBuilder {
public:
  RequestBuilder& method(std::string m) { r_.method = std::move(m); return *this; }
  RequestBuilder& url(std::string u) { r_.url = std::move(u); return *this; }
  RequestBuilder& body(std::string b) { r_.body = std::move(b); return *this; }
  Request build() { return std::move(r_); }   // 链式返回左值也可调用；deducing this 变体见 crtp
private: Request r_{"GET", "/", "", ""};
};
inline std::string demo() {
  auto r = RequestBuilder{}.method("POST").url("/api").body("{}").build();
  return "classic builder " + r.method + " " + r.url + " " + r.body;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::builder::variants::classic

#pragma once
// Builder — ranges / views 函数式管线
// 模式意图: 将一个复杂对象的构建与表示分离，使同样的构建过程可创建不同表示
// 编译单元: creational/builder/variants/ranges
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

namespace cpp23p::patterns::creational::builder::variants::ranges {
struct Req { std::string method = "GET"; std::vector<std::string> parts; };
inline std::string demo() {
  std::vector<std::string> raw{"POST", "/api", "json", "auth"};
  Req r; r.method = raw.front();
  auto rest = raw | std::views::drop(1) | std::views::transform([](std::string s) { return "[" + s + "]"; });
  for (auto&& s : rest) r.parts.push_back(s);
  std::string out = "ranges builder " + r.method;
  for (auto& p : r.parts) out += " " + p;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::builder::variants::ranges

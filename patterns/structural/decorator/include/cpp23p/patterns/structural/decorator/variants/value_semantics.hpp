#pragma once
// Decorator — 值语义 + variant / expected 错误通道
// 模式意图: 动态地给对象添加额外职责，比生成子类更灵活
// 编译单元: structural/decorator/variants/value_semantics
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

namespace cpp23p::patterns::structural::decorator::variants::value_semantics {
using Layer = std::function<std::string(std::string)>;
inline std::string draw(std::string s, const std::vector<Layer>& layers) {
  for (auto it = layers.rbegin(); it != layers.rend(); ++it) s = (*it)(s);
  return s;   // 值语义组合，无虚继承链
}
inline std::string demo() {
  return "value_semantics decorator " + draw("hi", {[](std::string x) { return "(" + x + ")"; }, [](std::string x) { return "{" + x + "}"; }});
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::decorator::variants::value_semantics

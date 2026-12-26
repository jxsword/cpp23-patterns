#pragma once
// Adapter — 值语义 + variant / expected 错误通道
// 模式意图: 将一个类的接口转换成客户希望的另一个接口
// 编译单元: structural/adapter/variants/value_semantics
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

namespace cpp23p::patterns::structural::adapter::variants::value_semantics {
using LogEvent = std::variant<std::string, int>;
inline cpp23p::compat::expected<std::string, std::string> to_text(const LogEvent& e) {
  if (auto p = std::get_if<std::string>(&e)) return *p;
  return std::to_string(std::get<int>(e));   // 数据适配走值语义而非继承
}
inline std::string demo() { return "value_semantics adapter " + *to_text(LogEvent{42}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::adapter::variants::value_semantics

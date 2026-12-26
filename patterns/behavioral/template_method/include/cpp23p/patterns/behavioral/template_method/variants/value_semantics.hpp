#pragma once
// Template Method — 值语义 + variant / expected 错误通道
// 模式意图: 定义算法骨架，将一些步骤延迟到子类
// 编译单元: behavioral/template_method/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::template_method::variants::value_semantics {
using Hook = std::function<std::string()>;
inline cpp23p::compat::expected<std::string, std::string> run(const std::vector<Hook>& hooks) {
  if (hooks.empty()) return cpp23p::compat::unexpected<std::string>("no hooks");
  std::string s; for (auto& h : hooks) s += "/" + h();
  return s;   // 钩子即值，骨架由容器编排
}
inline std::string demo() { return "value_semantics template_method" + *run({[] { return "value"; }}); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::template_method::variants::value_semantics

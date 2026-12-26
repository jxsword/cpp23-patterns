#pragma once
// Memento — 值语义 + variant / expected 错误通道
// 模式意图: 在不破坏封装的前提下捕获对象内部状态，并在之外保存以便恢复
// 编译单元: behavioral/memento/variants/value_semantics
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

namespace cpp23p::patterns::behavioral::memento::variants::value_semantics {
struct Snapshot { std::string text; };
inline cpp23p::compat::expected<Snapshot, std::string> restore(const std::vector<Snapshot>& h, std::size_t i) {
  if (i >= h.size()) return cpp23p::compat::unexpected<std::string>("no such snapshot");
  return h[i];   // 快照即不可变值
}
inline std::string demo() {
  std::vector<Snapshot> h{{"value-v1"}};
  auto r = restore(h, 0);
  return "value_semantics memento " + (r ? r->text : r.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::memento::variants::value_semantics

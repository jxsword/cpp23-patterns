#pragma once
// Memento — CRTP 静态多态（零虚函数开销）
// 模式意图: 在不破坏封装的前提下捕获对象内部状态，并在之外保存以便恢复
// 编译单元: behavioral/memento/variants/crtp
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

namespace cpp23p::patterns::behavioral::memento::variants::crtp {
template <class D> struct OriginatorBase {
  std::string snapshot() const { return static_cast<const D&>(*this).text; }
  void rollback(std::string s) { static_cast<D&>(*this).text = std::move(s); }
};
struct Doc : OriginatorBase<Doc> { std::string text = "crtp"; };
inline std::string demo() { Doc d; auto m = d.snapshot(); d.text += "!"; d.rollback(m); return "crtp memento " + d.text; }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::memento::variants::crtp

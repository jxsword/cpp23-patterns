#pragma once
// Proxy — CRTP 静态多态（零虚函数开销）
// 模式意图: 为其他对象提供一种代理以控制对这个对象的访问
// 编译单元: structural/proxy/variants/crtp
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

namespace cpp23p::patterns::structural::proxy::variants::crtp {
template <class D> struct ProxyBase {
  mutable std::unique_ptr<D> real;   // 不能用 optional<D>：D 派生自本基类会造成递归不完整类型
  std::string text() const { if (!real) real = std::make_unique<D>(); return real->load(); }
};
struct Heavy : ProxyBase<Heavy> { std::string load() const { return "crtp-loaded"; } };
inline std::string demo() { Heavy h; return "crtp proxy " + h.text(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::proxy::variants::crtp

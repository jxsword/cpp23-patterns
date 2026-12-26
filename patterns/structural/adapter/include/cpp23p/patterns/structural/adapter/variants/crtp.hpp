#pragma once
// Adapter — CRTP 静态多态（零虚函数开销）
// 模式意图: 将一个类的接口转换成客户希望的另一个接口
// 编译单元: structural/adapter/variants/crtp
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

namespace cpp23p::patterns::structural::adapter::variants::crtp {
template <class D, class Adaptee> struct AdapterBase {
  explicit AdapterBase(Adaptee& x) : a(x) {}
  Adaptee& a;
  void log(std::string_view s) const { static_cast<const D&>(*this).forward(s); }
};
struct ToLegacy : AdapterBase<ToLegacy, std::string> {
  explicit ToLegacy(std::string& s) : AdapterBase(s) {}
  void forward(std::string_view s) const { a = std::string(s); }
};
inline std::string demo() {
  std::string sink; ToLegacy t{sink}; t.log("crtp");
  return "crtp adapter " + sink;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::adapter::variants::crtp

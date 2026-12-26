#pragma once
// Bridge — CRTP 静态多态（零虚函数开销）
// 模式意图: 将抽象部分与实现部分分离，使二者可独立变化
// 编译单元: structural/bridge/variants/crtp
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

namespace cpp23p::patterns::structural::bridge::variants::crtp {
template <class Impl> struct ShapeBase {
  Impl impl;
  std::string draw() const { return impl.tag() + "/circle"; }
};
struct VectorImpl { std::string tag() const { return "crtp-vector"; } };
inline std::string demo() { return "crtp bridge " + ShapeBase<VectorImpl>{}.draw(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::bridge::variants::crtp

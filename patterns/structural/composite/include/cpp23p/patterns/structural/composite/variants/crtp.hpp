#pragma once
// Composite — CRTP 静态多态（零虚函数开销）
// 模式意图: 将对象组合成树形结构以表示部分-整体层次，使客户一致对待单个与组合对象
// 编译单元: structural/composite/variants/crtp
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

namespace cpp23p::patterns::structural::composite::variants::crtp {
template <class D> struct CompositeBase {
  std::vector<D> children;
  std::string draw() const {
    std::string s = "group(";
    for (auto& c : children) s += c.draw() + " ";
    return s + ")";
  }
};
struct Node : CompositeBase<Node> { std::string tag = "node"; std::string draw() const { return children.empty() ? tag : tag + CompositeBase<Node>::draw(); } };
inline std::string demo() { Node n; n.children.push_back(Node{}); return "crtp composite " + n.draw(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::composite::variants::crtp

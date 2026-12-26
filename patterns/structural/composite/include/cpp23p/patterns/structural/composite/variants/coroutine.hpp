#pragma once
// Composite — coroutines / generator 惰性序列
// 模式意图: 将对象组合成树形结构以表示部分-整体层次，使客户一致对待单个与组合对象
// 编译单元: structural/composite/variants/coroutine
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
#include <coroutine>

namespace cpp23p::patterns::structural::composite::variants::coroutine {
struct Node { std::string name; std::vector<Node> kids; };
cpp23p::compat::generator<std::string> traverse(const Node& n) {
  co_yield n.name;
  for (auto& k : n.kids) for (auto&& s : traverse(k)) co_yield s;   // 递归惰性遍历
}
inline std::string demo() {
  Node root{"root", {{"leaf", {}}, {"branch", {{"leaf2", {}}}}}};
  std::string out = "coroutine composite";
  for (auto&& s : traverse(root)) out += " " + s;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::composite::variants::coroutine

#pragma once
// Flyweight — CRTP 静态多态（零虚函数开销）
// 模式意图: 运用共享技术有效地支持大量细粒度对象
// 编译单元: structural/flyweight/variants/crtp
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

namespace cpp23p::patterns::structural::flyweight::variants::crtp {
template <class D> struct PoolBase {
  std::map<int, D> pool;
  const D& get(int k) { auto [it, _] = pool.emplace(k, D{k}); return it->second; }
};
struct Cell : PoolBase<Cell> { explicit Cell(int k = 0) : key(k) {} int key; std::string render() const { return "cell" + std::to_string(key); } };
inline std::string demo() { Cell c; return "crtp flyweight " + c.get(3).render(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::flyweight::variants::crtp

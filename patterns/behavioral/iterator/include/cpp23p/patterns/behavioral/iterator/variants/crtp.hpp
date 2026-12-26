#pragma once
// Iterator — CRTP 静态多态（零虚函数开销）
// 模式意图: 提供一种方法顺序访问聚合对象各元素，而不暴露其内部表示
// 编译单元: behavioral/iterator/variants/crtp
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

namespace cpp23p::patterns::behavioral::iterator::variants::crtp {
template <class D> struct IterBase {
  std::string drain() { std::string s; while (static_cast<D&>(*this).has_next()) s += " " + std::to_string(static_cast<D&>(*this).next()); return s; }
};
struct Count : IterBase<Count> { int i = 0; bool has_next() { return i < 3; } int next() { return ++i; } };
inline std::string demo() { return "crtp iterator" + Count{}.drain(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::iterator::variants::crtp

#pragma once
// Iterator — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 提供一种方法顺序访问聚合对象各元素，而不暴露其内部表示
// 编译单元: behavioral/iterator/variants/concepts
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

namespace cpp23p::patterns::behavioral::iterator::variants::concepts {
template <class I> concept IteratorLike = requires(I i) { { i.has_next() } -> std::convertible_to<bool>; { i.next() } -> std::convertible_to<int>; };
struct VecIter { const std::vector<int>& v; std::size_t i = 0;
  bool has_next() const { return i < v.size(); } int next() { return v[i++]; } };
template <IteratorLike I> std::string drain(I& i) { std::string s; while (i.has_next()) s += " " + std::to_string(i.next()); return s; }
inline std::string demo() { static_assert(IteratorLike<VecIter>); std::vector<int> v{4, 5}; VecIter it{v}; return "concepts iterator" + drain(it); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::iterator::variants::concepts

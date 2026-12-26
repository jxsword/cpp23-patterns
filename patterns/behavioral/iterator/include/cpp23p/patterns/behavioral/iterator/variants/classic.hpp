#pragma once
// Iterator — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 提供一种方法顺序访问聚合对象各元素，而不暴露其内部表示
// 编译单元: behavioral/iterator/variants/classic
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

namespace cpp23p::patterns::behavioral::iterator::variants::classic {
class IntIter {
public: explicit IntIter(const std::vector<int>& v) : v_(v) {}
  bool has_next() const { return pos_ < v_.size(); }
  int next() { return v_[pos_++]; }
private: const std::vector<int>& v_; std::size_t pos_ = 0;
};
inline std::string demo() {
  std::vector<int> v{1, 2, 3}; IntIter it(v);
  std::string out = "classic iterator";
  while (it.has_next()) out += " " + std::to_string(it.next());
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::iterator::variants::classic

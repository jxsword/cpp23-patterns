#pragma once
// Prototype — coroutines / generator 惰性序列
// 模式意图: 用原型实例指定创建对象的种类，并通过拷贝原型创建新对象
// 编译单元: creational/prototype/variants/coroutine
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

namespace cpp23p::patterns::creational::prototype::variants::coroutine {
template <class T> cpp23p::compat::generator<T> replicate(const T& proto, int n) {
  for (int i = 0; i < n; ++i) co_yield proto;
}
inline std::string demo() {
  std::string out = "coroutine prototype";
  int n = 0;
  for (auto&& s : replicate(std::string{"shape"}, 3)) { out += " " + s; ++n; }
  return out + " n=" + std::to_string(n);
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::prototype::variants::coroutine

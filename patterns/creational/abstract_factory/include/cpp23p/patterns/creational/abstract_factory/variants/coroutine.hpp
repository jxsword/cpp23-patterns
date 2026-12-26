#pragma once
// Abstract Factory — coroutines / generator 惰性序列
// 模式意图: 提供一个创建一系列相关或相互依赖对象的接口，无需指定具体类
// 编译单元: creational/abstract_factory/variants/coroutine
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

namespace cpp23p::patterns::creational::abstract_factory::variants::coroutine {
cpp23p::compat::generator<std::string> kit_parts() {
  co_yield "dark-btn"; co_yield "dark-box"; co_yield "dark-menu";
}
inline std::string demo() {
  std::string out = "coroutine abstract_factory";
  for (auto&& p : kit_parts()) out += " " + p;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::abstract_factory::variants::coroutine

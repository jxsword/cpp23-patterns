#pragma once
// Factory Method — coroutines / generator 惰性序列
// 模式意图: 定义创建对象的接口，让子类决定实例化哪一个类
// 编译单元: creational/factory_method/variants/coroutine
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

namespace cpp23p::patterns::creational::factory_method::variants::coroutine {
cpp23p::compat::generator<std::string> button_stream() {
  co_yield "win-button"; co_yield "mac-button";
}
inline std::string demo() {
  std::string out = "coroutine factory_method";
  for (auto&& b : button_stream()) out += " " + b;
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::factory_method::variants::coroutine

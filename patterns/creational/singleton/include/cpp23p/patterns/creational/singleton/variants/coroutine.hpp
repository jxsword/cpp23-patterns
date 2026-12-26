#pragma once
// Singleton — coroutines / generator 惰性序列
// 模式意图: 保证一个类仅有一个实例，并提供一个访问它的全局点
// 编译单元: creational/singleton/variants/coroutine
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

namespace cpp23p::patterns::creational::singleton::variants::coroutine {
cpp23p::compat::generator<std::string> config_stream() {
  co_yield "mode=coroutine";
  co_yield "tier=23";
}
inline std::string demo() {
  static auto& src = *new std::vector<std::string>{};  // 单例式惰性数据源
  for (auto&& s : config_stream()) src.push_back(s);
  return "coroutine singleton items=" + std::to_string(src.size());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::singleton::variants::coroutine

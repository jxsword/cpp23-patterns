#pragma once
// Observer — coroutines / generator 惰性序列
// 模式意图: 定义对象间一对多依赖，一个对象状态改变时所有依赖者得到通知并自动更新
// 编译单元: behavioral/observer/variants/coroutine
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

namespace cpp23p::patterns::behavioral::observer::variants::coroutine {
cpp23p::compat::generator<int> sensor() { co_yield 20; co_yield 21; co_yield 22; }
inline std::string demo() {
  std::string out = "coroutine observer";
  for (int t : sensor()) out += " t=" + std::to_string(t);   // 惰性事件流即观察者模型
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::observer::variants::coroutine

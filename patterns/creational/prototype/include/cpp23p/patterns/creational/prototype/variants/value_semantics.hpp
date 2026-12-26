#pragma once
// Prototype — 值语义 + variant / expected 错误通道
// 模式意图: 用原型实例指定创建对象的种类，并通过拷贝原型创建新对象
// 编译单元: creational/prototype/variants/value_semantics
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

namespace cpp23p::patterns::creational::prototype::variants::value_semantics {
using Shape = std::variant<std::string, int>;
inline Shape clone(Shape s) { return s; }   // 值语义天然可复制，无需虚 clone
inline std::string demo() {
  auto s = clone(Shape{"triangle"});
  return "value_semantics prototype " + std::get<std::string>(s);
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::prototype::variants::value_semantics

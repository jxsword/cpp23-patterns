#pragma once
// Prototype — CRTP 静态多态（零虚函数开销）
// 模式意图: 用原型实例指定创建对象的种类，并通过拷贝原型创建新对象
// 编译单元: creational/prototype/variants/crtp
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

namespace cpp23p::patterns::creational::prototype::variants::crtp {
template <class D> struct Prototype {
  D clone() const { return static_cast<const D&>(*this); }
  D with_scale(int s) const { D d = clone(); d.scale = s; return d; }
};
struct Dot : Prototype<Dot> { int scale = 1; std::string draw() const { return "dot*" + std::to_string(scale); } };
inline std::string demo() { return "crtp prototype " + Dot{}.with_scale(4).draw(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::prototype::variants::crtp

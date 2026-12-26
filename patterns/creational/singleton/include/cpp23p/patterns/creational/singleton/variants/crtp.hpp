#pragma once
// Singleton — CRTP 静态多态（零虚函数开销）
// 模式意图: 保证一个类仅有一个实例，并提供一个访问它的全局点
// 编译单元: creational/singleton/variants/crtp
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

namespace cpp23p::patterns::creational::singleton::variants::crtp {
template <class Derived> struct SingletonBase {
  static Derived& instance() { static Derived d; return d; }
  SingletonBase(const SingletonBase&) = delete;
protected: SingletonBase() = default;
};
struct Registry : SingletonBase<Registry> {
  void put(std::string v) { value_ = std::move(v); }
  std::string value() const { return value_; }
  std::string value_ = "crtp";
};
inline std::string demo() {
  auto& r = Registry::instance();
  return "crtp singleton value=" + r.value() + " same=" + (&r == &SingletonBase<Registry>::instance() ? "yes" : "no");
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::singleton::variants::crtp

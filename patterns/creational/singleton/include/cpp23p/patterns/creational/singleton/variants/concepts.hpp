#pragma once
// Singleton — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 保证一个类仅有一个实例，并提供一个访问它的全局点
// 编译单元: creational/singleton/variants/concepts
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

namespace cpp23p::patterns::creational::singleton::variants::concepts {
template <class T>
concept SingletonLike = requires(T& t, std::string_view k) {
  { t.set(std::string(k), std::string(k)) } -> std::same_as<void>;
  { t.get(k) } -> std::convertible_to<std::string>;
};
template <SingletonLike T> struct InstanceOf { static T& get() { static T t; return t; } };
struct Registry {
  void set(std::string k, std::string v) { m_[std::move(k)] = std::move(v); }
  std::string get(std::string_view k) const { auto i = m_.find(std::string(k)); return i == m_.end() ? "?" : i->second; }
  std::map<std::string, std::string> m_;
};
static_assert(SingletonLike<Registry>);
inline std::string demo() {
  InstanceOf<Registry>::get().set("mode", "concepts");
  return "concepts singleton mode=" + InstanceOf<Registry>::get().get("mode");
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::singleton::variants::concepts

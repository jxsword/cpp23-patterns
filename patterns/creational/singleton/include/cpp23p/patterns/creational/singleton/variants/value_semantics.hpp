#pragma once
// Singleton — 值语义 + variant / expected 错误通道
// 模式意图: 保证一个类仅有一个实例，并提供一个访问它的全局点
// 编译单元: creational/singleton/variants/value_semantics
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

namespace cpp23p::patterns::creational::singleton::variants::value_semantics {
struct ConfigSnapshot {
  std::map<std::string, std::string> data;
  cpp23p::compat::expected<std::string, std::string> get(std::string_view k) const {
    auto i = data.find(std::string(k));
    if (i == data.end()) return cpp23p::compat::unexpected<std::string>("missing key");
    return i->second;
  }
};
inline std::string demo() {
  const ConfigSnapshot snap{{{"mode", "value"}}};  // 不可变值替代全局可变单例
  auto v = snap.get("mode");
  return "value_semantics singleton mode=" + (v ? *v : v.error());
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::singleton::variants::value_semantics

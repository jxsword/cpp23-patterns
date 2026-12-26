#pragma once
// Singleton — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 保证一个类仅有一个实例，并提供一个访问它的全局点
// 编译单元: creational/singleton/variants/classic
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

namespace cpp23p::patterns::creational::singleton::variants::classic {
class Config {
public:
  static Config& instance() { static Config c; return c; }
  Config(const Config&) = delete; Config& operator=(const Config&) = delete;
  void set(std::string k, std::string v) { data_[std::move(k)] = std::move(v); }
  std::string get(std::string_view k) const {
    auto it = data_.find(std::string(k)); return it == data_.end() ? "?" : it->second; }
private:
  Config() = default;
  std::map<std::string, std::string> data_;
};
inline std::string demo() {
  auto& a = Config::instance(); auto& b = Config::instance();
  a.set("mode", "singleton");
  return "classic singleton same=" + std::string(&a == &b ? "yes" : "no") + " mode=" + b.get("mode");
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::singleton::variants::classic

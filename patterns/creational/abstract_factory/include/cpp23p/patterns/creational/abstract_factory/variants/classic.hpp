#pragma once
// Abstract Factory — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 提供一个创建一系列相关或相互依赖对象的接口，无需指定具体类
// 编译单元: creational/abstract_factory/variants/classic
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

namespace cpp23p::patterns::creational::abstract_factory::variants::classic {
struct Button { virtual ~Button() = default; virtual std::string label() const = 0; };
struct Checkbox { virtual ~Checkbox() = default; virtual std::string mark() const = 0; };
struct BtnLight : Button { std::string label() const override { return "light-btn"; } };
struct BtnDark : Button { std::string label() const override { return "dark-btn"; } };
struct BoxLight : Checkbox { std::string mark() const override { return "light-box"; } };
struct BoxDark : Checkbox { std::string mark() const override { return "dark-box"; } };
struct ThemeFactory {
  virtual ~ThemeFactory() = default;
  virtual std::unique_ptr<Button> button() const = 0;
  virtual std::unique_ptr<Checkbox> checkbox() const = 0;
};
struct LightFactory : ThemeFactory {
  std::unique_ptr<Button> button() const override { return std::make_unique<BtnLight>(); }
  std::unique_ptr<Checkbox> checkbox() const override { return std::make_unique<BoxLight>(); }
};
struct DarkFactory : ThemeFactory {
  std::unique_ptr<Button> button() const override { return std::make_unique<BtnDark>(); }
  std::unique_ptr<Checkbox> checkbox() const override { return std::make_unique<BoxDark>(); }
};
inline std::string demo() {
  LightFactory l; DarkFactory d;
  return "classic abstract_factory " + l.button()->label() + " " + d.checkbox()->mark();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::abstract_factory::variants::classic

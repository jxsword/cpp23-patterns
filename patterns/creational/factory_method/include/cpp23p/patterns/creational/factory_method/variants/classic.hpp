#pragma once
// Factory Method — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 定义创建对象的接口，让子类决定实例化哪一个类
// 编译单元: creational/factory_method/variants/classic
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

namespace cpp23p::patterns::creational::factory_method::variants::classic {
struct Button { virtual ~Button() = default; virtual std::string render() const = 0; };
struct WinButton : Button { std::string render() const override { return "win-button"; } };
struct MacButton : Button { std::string render() const override { return "mac-button"; } };
struct Dialog {
  virtual ~Dialog() = default;
  virtual std::unique_ptr<Button> create_button() const = 0;
  std::string render() const { return create_button()->render(); }
};
struct WinDialog : Dialog { std::unique_ptr<Button> create_button() const override { return std::make_unique<WinButton>(); } };
struct MacDialog : Dialog { std::unique_ptr<Button> create_button() const override { return std::make_unique<MacButton>(); } };
inline std::string demo() {
  WinDialog w; MacDialog m;
  return "classic factory_method " + w.render() + " " + m.render();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::factory_method::variants::classic

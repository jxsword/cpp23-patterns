#pragma once
// Chain of Responsibility — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 使多个对象都有机会处理请求，避免请求发送者与接收者耦合
// 编译单元: behavioral/chain_of_responsibility/variants/classic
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

namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::classic {
struct Handler {
  virtual ~Handler() = default;
  virtual std::string handle(int level) const = 0;
  void set_next(std::unique_ptr<Handler> n) { next_ = std::move(n); }
protected: std::unique_ptr<Handler> next_;
};
struct Level : Handler {
  Level(int c, std::string t) : capacity(c), tag(std::move(t)) {}
  int capacity; std::string tag;
  std::string handle(int lv) const override {
    if (lv <= capacity) return tag + "-approved";
    return next_ ? next_->handle(lv) : "rejected";
  }
};
inline std::string demo() {
  auto head = std::make_unique<Level>(1, "lead");
  head->set_next(std::make_unique<Level>(5, "manager"));
  return "classic chain " + head->handle(3);
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::chain_of_responsibility::variants::classic

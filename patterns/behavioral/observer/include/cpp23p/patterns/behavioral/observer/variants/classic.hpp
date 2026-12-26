#pragma once
// Observer — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 定义对象间一对多依赖，一个对象状态改变时所有依赖者得到通知并自动更新
// 编译单元: behavioral/observer/variants/classic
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

namespace cpp23p::patterns::behavioral::observer::variants::classic {
struct Observer { virtual ~Observer() = default; virtual void update(int t) = 0; };
struct Subject {
  void attach(std::shared_ptr<Observer> o) { obs_.push_back(std::move(o)); }
  void set(int t) { value_ = t; for (auto& o : obs_) o->update(t); }
  int value() const { return value_; }
private: std::vector<std::shared_ptr<Observer>> obs_; int value_ = 0;
};
struct Display : Observer { std::string seen; void update(int t) override { seen = std::to_string(t); } };
inline std::string demo() {
  Subject s; auto d = std::make_shared<Display>(); s.attach(d); s.set(23);
  return "classic observer " + d->seen;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::observer::variants::classic

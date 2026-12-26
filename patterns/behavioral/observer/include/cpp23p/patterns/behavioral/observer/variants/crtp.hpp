#pragma once
// Observer — CRTP 静态多态（零虚函数开销）
// 模式意图: 定义对象间一对多依赖，一个对象状态改变时所有依赖者得到通知并自动更新
// 编译单元: behavioral/observer/variants/crtp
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

namespace cpp23p::patterns::behavioral::observer::variants::crtp {
template <class D> struct SubjectBase {
  std::vector<D> subs;
  void emit(int t) { for (auto& s : subs) static_cast<D&>(s).on(t); }
};
struct Sink : SubjectBase<Sink> { std::string last; void on(int t) { last = std::to_string(t); } };
inline std::string demo() { Sink s; s.subs.push_back(Sink{}); s.emit(5); return "crtp observer " + s.subs[0].last; }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::observer::variants::crtp

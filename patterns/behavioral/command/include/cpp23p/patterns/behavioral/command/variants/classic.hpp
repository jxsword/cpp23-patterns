#pragma once
// Command — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 将请求封装为对象，从而支持参数化、排队、日志与撤销
// 编译单元: behavioral/command/variants/classic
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

namespace cpp23p::patterns::behavioral::command::variants::classic {
struct Command { virtual ~Command() = default; virtual void execute() = 0; virtual void undo() = 0; };
struct Editor { std::string text; };
struct Append : Command {
  Append(Editor& ed, std::string v) : e(ed), s(std::move(v)) {}
  Editor& e; std::string s;
  void execute() override { e.text += s; }
  void undo() override { e.text.resize(e.text.size() - s.size()); }
};
inline std::string demo() {
  Editor e; Append c{e, "classic"}; c.execute(); c.undo(); c.execute();
  return "classic command " + e.text;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::command::variants::classic

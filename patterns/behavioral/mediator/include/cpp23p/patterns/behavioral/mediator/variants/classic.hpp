#pragma once
// Mediator — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 用一个中介对象封装一系列对象交互，使对象不必显式相互引用
// 编译单元: behavioral/mediator/variants/classic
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

namespace cpp23p::patterns::behavioral::mediator::variants::classic {
struct Colleague;
struct Mediator { virtual ~Mediator() = default; virtual void send(std::string from, std::string msg) = 0; };
struct Colleague {
  std::string name; Mediator* m = nullptr;
  void say(std::string s) const { if (m) m->send(name, s); }
  void receive(std::string s) { inbox.push_back(s); }
  std::vector<std::string> inbox;
};
struct Room : Mediator {
  std::vector<Colleague*> peers;
  void send(std::string from, std::string msg) override {
    for (auto* p : peers) if (p->name != from) p->receive(from + ":" + msg); }
};
inline std::string demo() {
  Room r; Colleague a{"a", &r, {}}, b{"b", &r, {}}; r.peers = {&a, &b};
  a.say("hi");
  return "classic mediator " + b.inbox.front();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::mediator::variants::classic

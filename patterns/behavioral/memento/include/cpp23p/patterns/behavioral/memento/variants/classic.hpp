#pragma once
// Memento — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 在不破坏封装的前提下捕获对象内部状态，并在之外保存以便恢复
// 编译单元: behavioral/memento/variants/classic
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

namespace cpp23p::patterns::behavioral::memento::variants::classic {
struct Memento { friend class Editor; private: std::string state; };
class Editor {
public: void type(std::string s) { text_ += s; }
  Memento save() const { Memento m; m.state = text_; return m; }
  void restore(const Memento& m) { text_ = m.state; }
  std::string text() const { return text_; }
private: std::string text_;
};
inline std::string demo() {
  Editor e; e.type("classic"); auto snap = e.save(); e.type("+more"); e.restore(snap);
  return "classic memento " + e.text();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::memento::variants::classic

#pragma once
// Composite — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 将对象组合成树形结构以表示部分-整体层次，使客户一致对待单个与组合对象
// 编译单元: structural/composite/variants/classic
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

namespace cpp23p::patterns::structural::composite::variants::classic {
struct Graphic {
  virtual ~Graphic() = default;
  virtual std::string draw() const = 0;
};
struct Dot : Graphic { std::string draw() const override { return "dot"; } };
class Group : public Graphic {
public:
  void add(std::unique_ptr<Graphic> g) { children_.push_back(std::move(g)); }
  std::string draw() const override {
    std::string s = "group(";
    for (auto& c : children_) s += c->draw() + " ";
    return s + ")";
  }
private: std::vector<std::unique_ptr<Graphic>> children_;
};
inline std::string demo() {
  Group root; root.add(std::make_unique<Dot>());
  Group sub; sub.add(std::make_unique<Dot>()); root.add(std::make_unique<Group>(std::move(sub)));
  return "classic composite " + root.draw();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::composite::variants::classic

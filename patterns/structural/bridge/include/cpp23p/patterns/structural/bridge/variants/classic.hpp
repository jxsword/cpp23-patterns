#pragma once
// Bridge — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 将抽象部分与实现部分分离，使二者可独立变化
// 编译单元: structural/bridge/variants/classic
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

namespace cpp23p::patterns::structural::bridge::variants::classic {
struct Renderer { virtual ~Renderer() = default; virtual std::string draw_circle() const = 0; };
struct VectorRenderer : Renderer { std::string draw_circle() const override { return "vector-circle"; } };
struct RasterRenderer : Renderer { std::string draw_circle() const override { return "raster-circle"; } };
class Shape {
public:
  explicit Shape(Renderer& r) : r_(r) {}
  virtual ~Shape() = default;
  virtual std::string draw() const { return r_.draw_circle(); }
protected: Renderer& r_;
};
struct Circle : Shape { using Shape::Shape; std::string draw() const override { return "circle/" + Shape::draw(); } };
inline std::string demo() {
  VectorRenderer v; RasterRenderer r; Circle a(v), b(r);
  return "classic bridge " + a.draw() + " " + b.draw();
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::bridge::variants::classic

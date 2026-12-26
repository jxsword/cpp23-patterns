#pragma once
// Prototype — ranges / views 函数式管线
// 模式意图: 用原型实例指定创建对象的种类，并通过拷贝原型创建新对象
// 编译单元: creational/prototype/variants/ranges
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

namespace cpp23p::patterns::creational::prototype::variants::ranges {
struct Glyph { std::string name; std::string draw() const { return name; } };
inline std::string demo() {
  std::vector<Glyph> protos{{"box"}, {"line"}};
  auto copies = protos | std::views::transform([](Glyph g) { g.name += "-copy"; return g; });
  std::string out = "ranges prototype";
  for (auto&& g : copies) out += " " + g.draw();
  return out;
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::creational::prototype::variants::ranges

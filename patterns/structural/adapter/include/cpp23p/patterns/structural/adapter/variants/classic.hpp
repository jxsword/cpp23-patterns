#pragma once
// Adapter — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 将一个类的接口转换成客户希望的另一个接口
// 编译单元: structural/adapter/variants/classic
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

namespace cpp23p::patterns::structural::adapter::variants::classic {
struct Target { virtual ~Target() = default; virtual void log(std::string_view msg) const = 0; };
struct LegacyLogger { void write_line(const char* s) const { (void)s; } };
class Adapter : public Target {
public:
  explicit Adapter(LegacyLogger l) : l_(l) {}
  void log(std::string_view msg) const override { l_.write_line(std::string(msg).c_str()); }
private: LegacyLogger l_;
};
inline std::string demo() {
  Adapter a{LegacyLogger{}};
  a.log("hello");
  return "classic adapter legacy->target ok";
}

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::adapter::variants::classic

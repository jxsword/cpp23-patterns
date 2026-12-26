#pragma once
// Adapter — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 将一个类的接口转换成客户希望的另一个接口
// 编译单元: structural/adapter/variants/concepts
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

namespace cpp23p::patterns::structural::adapter::variants::concepts {
template <class T> concept Loggable = requires(const T& t, std::string_view s) { { t.log(s) } -> std::same_as<void>; };
struct Legacy { std::string last; void write(const char* s) { last = s; } };
struct AdapteeAdapter {
  Legacy& src;
  void log(std::string_view s) const { src.write(std::string(s).c_str()); }
};
static_assert(Loggable<AdapteeAdapter>);
template <Loggable L> std::string use(L& l) { l.log("concepts"); return l.src.last; }
inline std::string demo() { Legacy l; AdapteeAdapter a{l}; return "concepts adapter " + use(a); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::adapter::variants::concepts

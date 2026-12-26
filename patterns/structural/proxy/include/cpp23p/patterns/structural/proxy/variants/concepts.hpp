#pragma once
// Proxy — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 为其他对象提供一种代理以控制对这个对象的访问
// 编译单元: structural/proxy/variants/concepts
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

namespace cpp23p::patterns::structural::proxy::variants::concepts {
template <class T> concept Document = requires(const T& t) { { t.text() } -> std::convertible_to<std::string>; };
struct Real { std::string text() const { return "real"; } };
template <Document D> class Lazy {
public: std::string text() const { if (!value_) value_ = D{}; return value_->text(); }
private: mutable std::optional<D> value_;
};
inline std::string demo() { static_assert(Document<Lazy<Real>>); return "concepts proxy " + Lazy<Real>{}.text(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::proxy::variants::concepts

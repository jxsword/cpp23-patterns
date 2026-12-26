#pragma once
// Proxy — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 为其他对象提供一种代理以控制对这个对象的访问
// 编译单元: structural/proxy/variants/classic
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

namespace cpp23p::patterns::structural::proxy::variants::classic {
struct Doc { virtual ~Doc() = default; virtual std::string text() const = 0; };
struct RealDoc : Doc { std::string text() const override { return "heavy-doc"; } };
class LazyDoc : public Doc {
public: std::string text() const override { if (!real_) real_ = std::make_unique<RealDoc>(); return real_->text(); }
private: mutable std::unique_ptr<RealDoc> real_;
};
inline std::string demo() { LazyDoc d; return "classic proxy " + d.text(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::proxy::variants::classic

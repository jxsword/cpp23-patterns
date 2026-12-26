#pragma once
// Memento — C++20 concepts 约束 + 编译期 static_assert
// 模式意图: 在不破坏封装的前提下捕获对象内部状态，并在之外保存以便恢复
// 编译单元: behavioral/memento/variants/concepts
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

namespace cpp23p::patterns::behavioral::memento::variants::concepts {
template <class T> concept Snapshotable = requires(T t) { { t.save() } -> std::convertible_to<std::string>; { t.restore(std::string{}) } -> std::same_as<void>; };
struct Editor { std::string text; std::string save() const { return text; } void restore(std::string s) { text = std::move(s); } };
template <Snapshotable T> std::string undo(T& t) { auto m = t.save(); t.text += "x"; t.restore(m); return t.text; }
inline std::string demo() { static_assert(Snapshotable<Editor>); Editor e{"concepts"}; return "concepts memento " + undo(e); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::memento::variants::concepts

#pragma once
// Facade — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 为子系统中的一组接口提供一个一致的高层界面
// 编译单元: structural/facade/variants/classic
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

namespace cpp23p::patterns::structural::facade::variants::classic {
struct Decoder { std::string open(std::string f) const { return "decoded:" + f; } };
struct Audio { std::string mix(std::string s) const { return s + "+audio"; } };
struct Render { std::string show(std::string s) const { return s + "+video"; } };
class Player {
public: std::string play(std::string f) const { return render_.show(audio_.mix(decoder_.open(f))); }
private: Decoder decoder_; Audio audio_; Render render_;
};
inline std::string demo() { return "classic facade " + Player{}.play("clip.mp4"); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::structural::facade::variants::classic

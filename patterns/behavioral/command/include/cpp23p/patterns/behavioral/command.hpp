#pragma once
// 推荐实现入口: Command → concepts 变体
#include <cpp23p/patterns/behavioral/command/variants/concepts.hpp>

namespace cpp23p::patterns::behavioral::command {
inline std::string run_demo() { return variants::concepts::run_demo(); }
}  // namespace cpp23p::patterns::behavioral::command

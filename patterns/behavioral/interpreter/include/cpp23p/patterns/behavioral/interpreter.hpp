#pragma once
// 推荐实现入口: Interpreter → concepts 变体
#include <cpp23p/patterns/behavioral/interpreter/variants/concepts.hpp>

namespace cpp23p::patterns::behavioral::interpreter {
inline std::string run_demo() { return variants::concepts::run_demo(); }
}  // namespace cpp23p::patterns::behavioral::interpreter

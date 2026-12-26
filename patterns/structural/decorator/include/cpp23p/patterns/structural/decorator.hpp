#pragma once
// 推荐实现入口: Decorator → concepts 变体
#include <cpp23p/patterns/structural/decorator/variants/concepts.hpp>

namespace cpp23p::patterns::structural::decorator {
inline std::string run_demo() { return variants::concepts::run_demo(); }
}  // namespace cpp23p::patterns::structural::decorator

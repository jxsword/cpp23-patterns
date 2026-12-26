#pragma once
// 推荐实现入口: Strategy → concepts 变体
#include <cpp23p/patterns/behavioral/strategy/variants/concepts.hpp>

namespace cpp23p::patterns::behavioral::strategy {
inline std::string run_demo() { return variants::concepts::run_demo(); }
}  // namespace cpp23p::patterns::behavioral::strategy

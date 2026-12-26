#pragma once
// 推荐实现入口: Mediator → concepts 变体
#include <cpp23p/patterns/behavioral/mediator/variants/concepts.hpp>

namespace cpp23p::patterns::behavioral::mediator {
inline std::string run_demo() { return variants::concepts::run_demo(); }
}  // namespace cpp23p::patterns::behavioral::mediator

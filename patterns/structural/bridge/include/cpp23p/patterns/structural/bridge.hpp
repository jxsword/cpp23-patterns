#pragma once
// 推荐实现入口: Bridge → concepts 变体
#include <cpp23p/patterns/structural/bridge/variants/concepts.hpp>

namespace cpp23p::patterns::structural::bridge {
inline std::string run_demo() { return variants::concepts::run_demo(); }
}  // namespace cpp23p::patterns::structural::bridge

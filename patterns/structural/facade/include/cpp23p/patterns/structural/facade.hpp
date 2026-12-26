#pragma once
// 推荐实现入口: Facade → ranges 变体
#include <cpp23p/patterns/structural/facade/variants/ranges.hpp>

namespace cpp23p::patterns::structural::facade {
inline std::string run_demo() { return variants::ranges::run_demo(); }
}  // namespace cpp23p::patterns::structural::facade

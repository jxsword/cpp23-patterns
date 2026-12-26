#pragma once
// 推荐实现入口: Template Method → concepts 变体
#include <cpp23p/patterns/behavioral/template_method/variants/concepts.hpp>

namespace cpp23p::patterns::behavioral::template_method {
inline std::string run_demo() { return variants::concepts::run_demo(); }
}  // namespace cpp23p::patterns::behavioral::template_method

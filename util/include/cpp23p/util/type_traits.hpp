#pragma once
#include <type_traits>
namespace cpp23p::util {
template <class T> using remove_cvref_t = std::remove_cvref_t<T>;
template <class... Ts> struct type_list {};
template <class T> inline constexpr bool always_false_v = false;
}  // namespace cpp23p::util

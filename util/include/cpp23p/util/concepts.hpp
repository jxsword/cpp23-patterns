#pragma once
#include <concepts>
#include <string>
namespace cpp23p::util {
template <class T> concept StringLike = std::convertible_to<T, std::string_view>;
template <class T> concept HasRunDemo = requires { { T::run_demo() } -> std::convertible_to<std::string>; };
template <class T, class... A> concept InvocableReturningString = std::invocable<T, A...> &&
  std::convertible_to<std::invoke_result_t<T, A...>, std::string>;
}  // namespace cpp23p::util

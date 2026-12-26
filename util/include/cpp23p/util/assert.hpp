#pragma once
#include <stdexcept>
#include <string_view>
namespace cpp23p::util {
inline void require(bool ok, std::string_view msg) {
  if (!ok) throw std::runtime_error(std::string(msg));
}
}  // namespace cpp23p::util

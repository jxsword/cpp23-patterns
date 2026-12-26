#pragma once
#include <cstdint>
#include <string>
namespace cpp23p::util {
inline std::string uuid_v4_like(std::uint64_t seed) {
  static constexpr char hex[] = "0123456789abcdef";
  std::string s = "00000000-0000-4000-8000-000000000000";
  for (int i = 0; i < 12; ++i) {
    std::uint64_t x = seed * 6364136223846793005ULL + 1442695040888963407ULL + i;
    s[s.size() - 1 - i] = hex[x & 0xF];
  }
  return s;
}
}  // namespace cpp23p::util

#pragma once
// 零依赖 mini 测试框架：CI 中 Catch2 可选，本地/沙盒无需联网即可跑全部测试。
#include <iostream>
#include <string>
namespace cpp23p::test {
inline int& failures() { static int n = 0; return n; }
inline bool contains(const std::string& s, const std::string& sub) {
  return s.find(sub) != std::string::npos;
}
inline void check(bool ok, const char* expr, const char* file, int line) {
  if (!ok) {
    ++failures();
    std::cerr << "CHECK FAILED: " << expr << " @ " << file << ":" << line << '\n';
  }
}
inline int summary() {
  if (failures()) std::cerr << failures() << " check(s) failed\n";
  else std::cout << "all checks passed\n";
  return failures() ? 1 : 0;
}
}  // namespace cpp23p::test
#define CPP23P_CHECK(x) cpp23p::test::check(static_cast<bool>(x), #x, __FILE__, __LINE__)

#pragma once
// std::print/println（C++23/26）缺失时用 ostream 回退，保持示例零第三方依赖。
#include <iostream>
#include <string>
#include <string_view>
namespace cpp23p::compat {
inline void println(std::string_view s) { std::cout << s << '\n'; }
inline void print(std::string_view fmt, std::string_view arg) {
  auto pos = fmt.find("{}");
  if (pos == std::string_view::npos) { std::cout << fmt; return; }
  std::cout << fmt.substr(0, pos) << arg << fmt.substr(pos + 2);
}
}  // namespace cpp23p::compat

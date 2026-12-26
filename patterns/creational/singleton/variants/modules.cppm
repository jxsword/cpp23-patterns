module;
#include <algorithm>
#include <cctype>
#include <concepts>
#include <coroutine>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <ranges>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
#include <cpp23p/compat/expected.hpp>
#include <cpp23p/compat/generator.hpp>
#include <cpp23p/compat/flat_map.hpp>
#include <cpp23p/compat/mdspan.hpp>
#include <cpp23p/compat/print.hpp>
#include <cpp23p/util/concepts.hpp>

export module cpp23p.patterns.creational.singleton;

export namespace cpp23p::patterns::creational::singleton::variants::modules {
inline std::string demo() {
  // 命名模块内同样可持有函数局部静态实例
  static int hits = 0;
  return "modules singleton hits=" + std::to_string(++hits);
}

export inline std::string run_demo() { return demo(); }
}  // namespace

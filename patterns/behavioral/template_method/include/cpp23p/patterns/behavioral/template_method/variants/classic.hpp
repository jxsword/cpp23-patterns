#pragma once
// Template Method — 传统 OOP 基线（虚函数 / 继承 / 多态）
// 模式意图: 定义算法骨架，将一些步骤延迟到子类
// 编译单元: behavioral/template_method/variants/classic
// 生成自 tools/gen；契约: 命名空间内须提供 inline std::string demo()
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

namespace cpp23p::patterns::behavioral::template_method::variants::classic {
class Importer {
public: virtual ~Importer() = default;
  std::string run() { return "open/" + parse() + "/close"; }
protected: virtual std::string parse() const = 0;
};
struct CsvImporter : Importer { std::string parse() const override { return "csv"; } };
inline std::string demo() { return "classic template_method " + CsvImporter{}.run(); }

inline std::string run_demo() { return demo(); }
}  // namespace cpp23p::patterns::behavioral::template_method::variants::classic

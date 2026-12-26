// Prototype demo: 依次运行该模式的全部 6 个可编译实现单元
// 第 7 个实现（modules 命名模块）由 CPP23P_BUILD_MODULES 门控的 target 覆盖
#include <cpp23p/compat/print.hpp>
#include <cpp23p/patterns/creational/prototype/variants/classic.hpp>
#include <cpp23p/patterns/creational/prototype/variants/concepts.hpp>
#include <cpp23p/patterns/creational/prototype/variants/crtp.hpp>
#include <cpp23p/patterns/creational/prototype/variants/ranges.hpp>
#include <cpp23p/patterns/creational/prototype/variants/coroutine.hpp>
#include <cpp23p/patterns/creational/prototype/variants/value_semantics.hpp>
#include <cpp23p/patterns/creational/prototype.hpp>

int main() {
  cpp23p::compat::println(cpp23p::patterns::creational::prototype::variants::classic::run_demo());
  cpp23p::compat::println(cpp23p::patterns::creational::prototype::variants::concepts::run_demo());
  cpp23p::compat::println(cpp23p::patterns::creational::prototype::variants::crtp::run_demo());
  cpp23p::compat::println(cpp23p::patterns::creational::prototype::variants::ranges::run_demo());
  cpp23p::compat::println(cpp23p::patterns::creational::prototype::variants::coroutine::run_demo());
  cpp23p::compat::println(cpp23p::patterns::creational::prototype::variants::value_semantics::run_demo());
  cpp23p::compat::println("recommended " + cpp23p::patterns::creational::prototype::run_demo());
  return 0;
}

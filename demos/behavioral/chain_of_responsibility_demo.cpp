// Chain of Responsibility demo: 依次运行该模式的全部 6 个可编译实现单元
// 第 7 个实现（modules 命名模块）由 CPP23P_BUILD_MODULES 门控的 target 覆盖
#include <cpp23p/compat/print.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility.hpp>

int main() {
  cpp23p::compat::println(cpp23p::patterns::behavioral::chain_of_responsibility::variants::classic::run_demo());
  cpp23p::compat::println(cpp23p::patterns::behavioral::chain_of_responsibility::variants::concepts::run_demo());
  cpp23p::compat::println(cpp23p::patterns::behavioral::chain_of_responsibility::variants::crtp::run_demo());
  cpp23p::compat::println(cpp23p::patterns::behavioral::chain_of_responsibility::variants::ranges::run_demo());
  cpp23p::compat::println(cpp23p::patterns::behavioral::chain_of_responsibility::variants::coroutine::run_demo());
  cpp23p::compat::println(cpp23p::patterns::behavioral::chain_of_responsibility::variants::value_semantics::run_demo());
  cpp23p::compat::println("recommended " + cpp23p::patterns::behavioral::chain_of_responsibility::run_demo());
  return 0;
}

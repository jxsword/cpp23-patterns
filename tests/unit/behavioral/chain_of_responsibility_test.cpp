// Chain of Responsibility 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/chain_of_responsibility.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::classic::run_demo(), "chain"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::concepts::run_demo(), "chain"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::crtp::run_demo(), "chain"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::ranges::run_demo(), "chain"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::coroutine::run_demo(), "chain"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::variants::value_semantics::run_demo(), "chain"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::chain_of_responsibility::run_demo(), "chain"));
  return cpp23p::test::summary();
}

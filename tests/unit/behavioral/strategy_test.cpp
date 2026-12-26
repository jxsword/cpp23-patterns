// Strategy 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/strategy/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/strategy/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/strategy/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/strategy/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/strategy/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/strategy/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/strategy.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::classic::run_demo(), "strategy"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::concepts::run_demo(), "strategy"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::crtp::run_demo(), "strategy"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::ranges::run_demo(), "strategy"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::coroutine::run_demo(), "strategy"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::variants::value_semantics::run_demo(), "strategy"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::strategy::run_demo(), "strategy"));
  return cpp23p::test::summary();
}

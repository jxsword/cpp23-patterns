// Mediator 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/mediator/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/mediator/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/mediator/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/mediator/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/mediator/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/mediator/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/mediator.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::classic::run_demo(), "mediator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::concepts::run_demo(), "mediator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::crtp::run_demo(), "mediator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::ranges::run_demo(), "mediator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::coroutine::run_demo(), "mediator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::variants::value_semantics::run_demo(), "mediator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::mediator::run_demo(), "mediator"));
  return cpp23p::test::summary();
}

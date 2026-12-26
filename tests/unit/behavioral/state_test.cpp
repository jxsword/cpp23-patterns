// State 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/state/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/state/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/state/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/state/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/state/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/state/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/state.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::classic::run_demo(), "state"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::concepts::run_demo(), "state"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::crtp::run_demo(), "state"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::ranges::run_demo(), "state"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::coroutine::run_demo(), "state"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::variants::value_semantics::run_demo(), "state"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::state::run_demo(), "state"));
  return cpp23p::test::summary();
}

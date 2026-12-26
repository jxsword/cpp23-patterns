// Observer 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/observer/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/observer/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/observer/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/observer/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/observer/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/observer/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/observer.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::classic::run_demo(), "observer"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::concepts::run_demo(), "observer"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::crtp::run_demo(), "observer"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::ranges::run_demo(), "observer"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::coroutine::run_demo(), "observer"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::variants::value_semantics::run_demo(), "observer"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::observer::run_demo(), "observer"));
  return cpp23p::test::summary();
}

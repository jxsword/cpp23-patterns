// Visitor 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/visitor/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/visitor/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/visitor/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/visitor/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/visitor/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/visitor/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/visitor.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::classic::run_demo(), "visitor"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::concepts::run_demo(), "visitor"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::crtp::run_demo(), "visitor"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::ranges::run_demo(), "visitor"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::coroutine::run_demo(), "visitor"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::variants::value_semantics::run_demo(), "visitor"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::visitor::run_demo(), "visitor"));
  return cpp23p::test::summary();
}

// Composite 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/structural/composite/variants/classic.hpp>
#include <cpp23p/patterns/structural/composite/variants/concepts.hpp>
#include <cpp23p/patterns/structural/composite/variants/crtp.hpp>
#include <cpp23p/patterns/structural/composite/variants/ranges.hpp>
#include <cpp23p/patterns/structural/composite/variants/coroutine.hpp>
#include <cpp23p/patterns/structural/composite/variants/value_semantics.hpp>
#include <cpp23p/patterns/structural/composite.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::classic::run_demo(), "composite"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::concepts::run_demo(), "composite"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::crtp::run_demo(), "composite"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::ranges::run_demo(), "composite"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::coroutine::run_demo(), "composite"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::variants::value_semantics::run_demo(), "composite"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::composite::run_demo(), "composite"));
  return cpp23p::test::summary();
}

// Facade 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/structural/facade/variants/classic.hpp>
#include <cpp23p/patterns/structural/facade/variants/concepts.hpp>
#include <cpp23p/patterns/structural/facade/variants/crtp.hpp>
#include <cpp23p/patterns/structural/facade/variants/ranges.hpp>
#include <cpp23p/patterns/structural/facade/variants/coroutine.hpp>
#include <cpp23p/patterns/structural/facade/variants/value_semantics.hpp>
#include <cpp23p/patterns/structural/facade.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::classic::run_demo(), "facade"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::concepts::run_demo(), "facade"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::crtp::run_demo(), "facade"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::ranges::run_demo(), "facade"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::coroutine::run_demo(), "facade"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::variants::value_semantics::run_demo(), "facade"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::facade::run_demo(), "facade"));
  return cpp23p::test::summary();
}

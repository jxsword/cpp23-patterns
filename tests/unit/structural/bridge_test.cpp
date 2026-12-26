// Bridge 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/structural/bridge/variants/classic.hpp>
#include <cpp23p/patterns/structural/bridge/variants/concepts.hpp>
#include <cpp23p/patterns/structural/bridge/variants/crtp.hpp>
#include <cpp23p/patterns/structural/bridge/variants/ranges.hpp>
#include <cpp23p/patterns/structural/bridge/variants/coroutine.hpp>
#include <cpp23p/patterns/structural/bridge/variants/value_semantics.hpp>
#include <cpp23p/patterns/structural/bridge.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::classic::run_demo(), "bridge"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::concepts::run_demo(), "bridge"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::crtp::run_demo(), "bridge"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::ranges::run_demo(), "bridge"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::coroutine::run_demo(), "bridge"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::variants::value_semantics::run_demo(), "bridge"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::bridge::run_demo(), "bridge"));
  return cpp23p::test::summary();
}

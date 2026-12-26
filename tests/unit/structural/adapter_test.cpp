// Adapter 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/structural/adapter/variants/classic.hpp>
#include <cpp23p/patterns/structural/adapter/variants/concepts.hpp>
#include <cpp23p/patterns/structural/adapter/variants/crtp.hpp>
#include <cpp23p/patterns/structural/adapter/variants/ranges.hpp>
#include <cpp23p/patterns/structural/adapter/variants/coroutine.hpp>
#include <cpp23p/patterns/structural/adapter/variants/value_semantics.hpp>
#include <cpp23p/patterns/structural/adapter.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::classic::run_demo(), "adapter"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::concepts::run_demo(), "adapter"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::crtp::run_demo(), "adapter"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::ranges::run_demo(), "adapter"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::coroutine::run_demo(), "adapter"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::variants::value_semantics::run_demo(), "adapter"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::adapter::run_demo(), "adapter"));
  return cpp23p::test::summary();
}

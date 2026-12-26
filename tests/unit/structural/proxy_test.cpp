// Proxy 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/structural/proxy/variants/classic.hpp>
#include <cpp23p/patterns/structural/proxy/variants/concepts.hpp>
#include <cpp23p/patterns/structural/proxy/variants/crtp.hpp>
#include <cpp23p/patterns/structural/proxy/variants/ranges.hpp>
#include <cpp23p/patterns/structural/proxy/variants/coroutine.hpp>
#include <cpp23p/patterns/structural/proxy/variants/value_semantics.hpp>
#include <cpp23p/patterns/structural/proxy.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::classic::run_demo(), "proxy"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::concepts::run_demo(), "proxy"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::crtp::run_demo(), "proxy"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::ranges::run_demo(), "proxy"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::coroutine::run_demo(), "proxy"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::variants::value_semantics::run_demo(), "proxy"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::proxy::run_demo(), "proxy"));
  return cpp23p::test::summary();
}

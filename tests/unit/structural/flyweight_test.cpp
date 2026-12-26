// Flyweight 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/structural/flyweight/variants/classic.hpp>
#include <cpp23p/patterns/structural/flyweight/variants/concepts.hpp>
#include <cpp23p/patterns/structural/flyweight/variants/crtp.hpp>
#include <cpp23p/patterns/structural/flyweight/variants/ranges.hpp>
#include <cpp23p/patterns/structural/flyweight/variants/coroutine.hpp>
#include <cpp23p/patterns/structural/flyweight/variants/value_semantics.hpp>
#include <cpp23p/patterns/structural/flyweight.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::classic::run_demo(), "flyweight"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::concepts::run_demo(), "flyweight"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::crtp::run_demo(), "flyweight"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::ranges::run_demo(), "flyweight"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::coroutine::run_demo(), "flyweight"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::variants::value_semantics::run_demo(), "flyweight"));
  CPP23P_CHECK(contains(cpp23p::patterns::structural::flyweight::run_demo(), "flyweight"));
  return cpp23p::test::summary();
}

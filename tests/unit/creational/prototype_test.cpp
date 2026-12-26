// Prototype 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/creational/prototype/variants/classic.hpp>
#include <cpp23p/patterns/creational/prototype/variants/concepts.hpp>
#include <cpp23p/patterns/creational/prototype/variants/crtp.hpp>
#include <cpp23p/patterns/creational/prototype/variants/ranges.hpp>
#include <cpp23p/patterns/creational/prototype/variants/coroutine.hpp>
#include <cpp23p/patterns/creational/prototype/variants/value_semantics.hpp>
#include <cpp23p/patterns/creational/prototype.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::classic::run_demo(), "prototype"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::concepts::run_demo(), "prototype"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::crtp::run_demo(), "prototype"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::ranges::run_demo(), "prototype"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::coroutine::run_demo(), "prototype"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::variants::value_semantics::run_demo(), "prototype"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::prototype::run_demo(), "prototype"));
  return cpp23p::test::summary();
}

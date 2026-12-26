// Singleton 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/creational/singleton/variants/classic.hpp>
#include <cpp23p/patterns/creational/singleton/variants/concepts.hpp>
#include <cpp23p/patterns/creational/singleton/variants/crtp.hpp>
#include <cpp23p/patterns/creational/singleton/variants/ranges.hpp>
#include <cpp23p/patterns/creational/singleton/variants/coroutine.hpp>
#include <cpp23p/patterns/creational/singleton/variants/value_semantics.hpp>
#include <cpp23p/patterns/creational/singleton.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::classic::run_demo(), "singleton"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::concepts::run_demo(), "singleton"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::crtp::run_demo(), "singleton"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::ranges::run_demo(), "singleton"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::coroutine::run_demo(), "singleton"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::variants::value_semantics::run_demo(), "singleton"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::singleton::run_demo(), "singleton"));
  return cpp23p::test::summary();
}

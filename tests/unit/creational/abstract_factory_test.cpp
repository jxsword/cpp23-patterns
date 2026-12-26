// Abstract Factory 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/creational/abstract_factory/variants/classic.hpp>
#include <cpp23p/patterns/creational/abstract_factory/variants/concepts.hpp>
#include <cpp23p/patterns/creational/abstract_factory/variants/crtp.hpp>
#include <cpp23p/patterns/creational/abstract_factory/variants/ranges.hpp>
#include <cpp23p/patterns/creational/abstract_factory/variants/coroutine.hpp>
#include <cpp23p/patterns/creational/abstract_factory/variants/value_semantics.hpp>
#include <cpp23p/patterns/creational/abstract_factory.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::classic::run_demo(), "factory"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::concepts::run_demo(), "factory"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::crtp::run_demo(), "factory"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::ranges::run_demo(), "factory"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::coroutine::run_demo(), "factory"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::variants::value_semantics::run_demo(), "factory"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::abstract_factory::run_demo(), "factory"));
  return cpp23p::test::summary();
}

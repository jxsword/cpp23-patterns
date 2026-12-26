// Builder 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/creational/builder/variants/classic.hpp>
#include <cpp23p/patterns/creational/builder/variants/concepts.hpp>
#include <cpp23p/patterns/creational/builder/variants/crtp.hpp>
#include <cpp23p/patterns/creational/builder/variants/ranges.hpp>
#include <cpp23p/patterns/creational/builder/variants/coroutine.hpp>
#include <cpp23p/patterns/creational/builder/variants/value_semantics.hpp>
#include <cpp23p/patterns/creational/builder.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::classic::run_demo(), "builder"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::concepts::run_demo(), "builder"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::crtp::run_demo(), "builder"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::ranges::run_demo(), "builder"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::coroutine::run_demo(), "builder"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::variants::value_semantics::run_demo(), "builder"));
  CPP23P_CHECK(contains(cpp23p::patterns::creational::builder::run_demo(), "builder"));
  return cpp23p::test::summary();
}

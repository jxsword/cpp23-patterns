// Iterator 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/iterator/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/iterator/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/iterator/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/iterator/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/iterator/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/iterator/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/iterator.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::classic::run_demo(), "iterator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::concepts::run_demo(), "iterator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::crtp::run_demo(), "iterator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::ranges::run_demo(), "iterator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::coroutine::run_demo(), "iterator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::variants::value_semantics::run_demo(), "iterator"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::iterator::run_demo(), "iterator"));
  return cpp23p::test::summary();
}

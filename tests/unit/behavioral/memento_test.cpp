// Memento 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/memento/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/memento/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/memento/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/memento/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/memento/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/memento/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/memento.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::classic::run_demo(), "memento"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::concepts::run_demo(), "memento"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::crtp::run_demo(), "memento"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::ranges::run_demo(), "memento"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::coroutine::run_demo(), "memento"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::variants::value_semantics::run_demo(), "memento"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::memento::run_demo(), "memento"));
  return cpp23p::test::summary();
}

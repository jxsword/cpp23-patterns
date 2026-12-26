// Interpreter 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/interpreter/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/interpreter/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/interpreter/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/interpreter/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/interpreter/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/interpreter/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/interpreter.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::classic::run_demo(), "interp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::concepts::run_demo(), "interp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::crtp::run_demo(), "interp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::ranges::run_demo(), "interp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::coroutine::run_demo(), "interp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::variants::value_semantics::run_demo(), "interp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::interpreter::run_demo(), "interp"));
  return cpp23p::test::summary();
}

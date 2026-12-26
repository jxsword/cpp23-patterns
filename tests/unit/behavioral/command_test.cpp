// Command 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/command/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/command/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/command/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/command/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/command/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/command/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/command.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::classic::run_demo(), "command"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::concepts::run_demo(), "command"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::crtp::run_demo(), "command"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::ranges::run_demo(), "command"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::coroutine::run_demo(), "command"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::variants::value_semantics::run_demo(), "command"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::command::run_demo(), "command"));
  return cpp23p::test::summary();
}

// Template Method 单元测试: 覆盖全部 6 个可编译实现 + 推荐入口
#include <cpp23p/test.hpp>
#include <cpp23p/patterns/behavioral/template_method/variants/classic.hpp>
#include <cpp23p/patterns/behavioral/template_method/variants/concepts.hpp>
#include <cpp23p/patterns/behavioral/template_method/variants/crtp.hpp>
#include <cpp23p/patterns/behavioral/template_method/variants/ranges.hpp>
#include <cpp23p/patterns/behavioral/template_method/variants/coroutine.hpp>
#include <cpp23p/patterns/behavioral/template_method/variants/value_semantics.hpp>
#include <cpp23p/patterns/behavioral/template_method.hpp>

int main() {
  using cpp23p::test::contains;
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::classic::run_demo(), "classic"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::classic::run_demo(), "template"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::concepts::run_demo(), "concepts"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::concepts::run_demo(), "template"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::crtp::run_demo(), "crtp"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::crtp::run_demo(), "template"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::ranges::run_demo(), "ranges"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::ranges::run_demo(), "template"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::coroutine::run_demo(), "coroutine"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::coroutine::run_demo(), "template"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::value_semantics::run_demo(), "value_semantics"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::variants::value_semantics::run_demo(), "template"));
  CPP23P_CHECK(contains(cpp23p::patterns::behavioral::template_method::run_demo(), "template"));
  return cpp23p::test::summary();
}

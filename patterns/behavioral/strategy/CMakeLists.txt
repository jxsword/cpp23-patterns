# 自动注册: Strategy (behavioral)
add_library(cpp23p_strategy INTERFACE)
add_library(cpp23p::strategy ALIAS cpp23p_strategy)
target_include_directories(cpp23p_strategy INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_strategy INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_strategy
    ${CMAKE_SOURCE_DIR}/demos/behavioral/strategy_demo.cpp)
  target_link_libraries(cpp23p_demo_strategy PRIVATE cpp23p_strategy)
  cpp23p_set_warnings(cpp23p_demo_strategy)
  cpp23p_set_sanitizer(cpp23p_demo_strategy)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_strategy
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/strategy_test.cpp)
  target_link_libraries(cpp23p_test_strategy PRIVATE cpp23p_strategy)
  cpp23p_set_warnings(cpp23p_test_strategy)
  cpp23p_set_sanitizer(cpp23p_test_strategy)
  add_test(NAME behavioral.strategy COMMAND cpp23p_test_strategy)
endif()

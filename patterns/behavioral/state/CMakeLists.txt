# 自动注册: State (behavioral)
add_library(cpp23p_state INTERFACE)
add_library(cpp23p::state ALIAS cpp23p_state)
target_include_directories(cpp23p_state INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_state INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_state
    ${CMAKE_SOURCE_DIR}/demos/behavioral/state_demo.cpp)
  target_link_libraries(cpp23p_demo_state PRIVATE cpp23p_state)
  cpp23p_set_warnings(cpp23p_demo_state)
  cpp23p_set_sanitizer(cpp23p_demo_state)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_state
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/state_test.cpp)
  target_link_libraries(cpp23p_test_state PRIVATE cpp23p_state)
  cpp23p_set_warnings(cpp23p_test_state)
  cpp23p_set_sanitizer(cpp23p_test_state)
  add_test(NAME behavioral.state COMMAND cpp23p_test_state)
endif()

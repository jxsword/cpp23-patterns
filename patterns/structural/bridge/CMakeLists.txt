# 自动注册: Bridge (structural)
add_library(cpp23p_bridge INTERFACE)
add_library(cpp23p::bridge ALIAS cpp23p_bridge)
target_include_directories(cpp23p_bridge INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_bridge INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_bridge
    ${CMAKE_SOURCE_DIR}/demos/structural/bridge_demo.cpp)
  target_link_libraries(cpp23p_demo_bridge PRIVATE cpp23p_bridge)
  cpp23p_set_warnings(cpp23p_demo_bridge)
  cpp23p_set_sanitizer(cpp23p_demo_bridge)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_bridge
    ${CMAKE_SOURCE_DIR}/tests/unit/structural/bridge_test.cpp)
  target_link_libraries(cpp23p_test_bridge PRIVATE cpp23p_bridge)
  cpp23p_set_warnings(cpp23p_test_bridge)
  cpp23p_set_sanitizer(cpp23p_test_bridge)
  add_test(NAME structural.bridge COMMAND cpp23p_test_bridge)
endif()

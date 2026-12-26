# 自动注册: Flyweight (structural)
add_library(cpp23p_flyweight INTERFACE)
add_library(cpp23p::flyweight ALIAS cpp23p_flyweight)
target_include_directories(cpp23p_flyweight INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_flyweight INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_flyweight
    ${CMAKE_SOURCE_DIR}/demos/structural/flyweight_demo.cpp)
  target_link_libraries(cpp23p_demo_flyweight PRIVATE cpp23p_flyweight)
  cpp23p_set_warnings(cpp23p_demo_flyweight)
  cpp23p_set_sanitizer(cpp23p_demo_flyweight)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_flyweight
    ${CMAKE_SOURCE_DIR}/tests/unit/structural/flyweight_test.cpp)
  target_link_libraries(cpp23p_test_flyweight PRIVATE cpp23p_flyweight)
  cpp23p_set_warnings(cpp23p_test_flyweight)
  cpp23p_set_sanitizer(cpp23p_test_flyweight)
  add_test(NAME structural.flyweight COMMAND cpp23p_test_flyweight)
endif()

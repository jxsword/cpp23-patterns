# 自动注册: Facade (structural)
add_library(cpp23p_facade INTERFACE)
add_library(cpp23p::facade ALIAS cpp23p_facade)
target_include_directories(cpp23p_facade INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_facade INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_facade
    ${CMAKE_SOURCE_DIR}/demos/structural/facade_demo.cpp)
  target_link_libraries(cpp23p_demo_facade PRIVATE cpp23p_facade)
  cpp23p_set_warnings(cpp23p_demo_facade)
  cpp23p_set_sanitizer(cpp23p_demo_facade)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_facade
    ${CMAKE_SOURCE_DIR}/tests/unit/structural/facade_test.cpp)
  target_link_libraries(cpp23p_test_facade PRIVATE cpp23p_facade)
  cpp23p_set_warnings(cpp23p_test_facade)
  cpp23p_set_sanitizer(cpp23p_test_facade)
  add_test(NAME structural.facade COMMAND cpp23p_test_facade)
endif()

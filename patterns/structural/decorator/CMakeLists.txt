# 自动注册: Decorator (structural)
add_library(cpp23p_decorator INTERFACE)
add_library(cpp23p::decorator ALIAS cpp23p_decorator)
target_include_directories(cpp23p_decorator INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_decorator INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_decorator
    ${CMAKE_SOURCE_DIR}/demos/structural/decorator_demo.cpp)
  target_link_libraries(cpp23p_demo_decorator PRIVATE cpp23p_decorator)
  cpp23p_set_warnings(cpp23p_demo_decorator)
  cpp23p_set_sanitizer(cpp23p_demo_decorator)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_decorator
    ${CMAKE_SOURCE_DIR}/tests/unit/structural/decorator_test.cpp)
  target_link_libraries(cpp23p_test_decorator PRIVATE cpp23p_decorator)
  cpp23p_set_warnings(cpp23p_test_decorator)
  cpp23p_set_sanitizer(cpp23p_test_decorator)
  add_test(NAME structural.decorator COMMAND cpp23p_test_decorator)
endif()

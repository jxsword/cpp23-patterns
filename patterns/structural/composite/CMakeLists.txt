# 自动注册: Composite (structural)
add_library(cpp23p_composite INTERFACE)
add_library(cpp23p::composite ALIAS cpp23p_composite)
target_include_directories(cpp23p_composite INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_composite INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_composite
    ${CMAKE_SOURCE_DIR}/demos/structural/composite_demo.cpp)
  target_link_libraries(cpp23p_demo_composite PRIVATE cpp23p_composite)
  cpp23p_set_warnings(cpp23p_demo_composite)
  cpp23p_set_sanitizer(cpp23p_demo_composite)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_composite
    ${CMAKE_SOURCE_DIR}/tests/unit/structural/composite_test.cpp)
  target_link_libraries(cpp23p_test_composite PRIVATE cpp23p_composite)
  cpp23p_set_warnings(cpp23p_test_composite)
  cpp23p_set_sanitizer(cpp23p_test_composite)
  add_test(NAME structural.composite COMMAND cpp23p_test_composite)
endif()

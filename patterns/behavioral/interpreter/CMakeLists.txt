# 自动注册: Interpreter (behavioral)
add_library(cpp23p_interpreter INTERFACE)
add_library(cpp23p::interpreter ALIAS cpp23p_interpreter)
target_include_directories(cpp23p_interpreter INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_interpreter INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_interpreter
    ${CMAKE_SOURCE_DIR}/demos/behavioral/interpreter_demo.cpp)
  target_link_libraries(cpp23p_demo_interpreter PRIVATE cpp23p_interpreter)
  cpp23p_set_warnings(cpp23p_demo_interpreter)
  cpp23p_set_sanitizer(cpp23p_demo_interpreter)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_interpreter
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/interpreter_test.cpp)
  target_link_libraries(cpp23p_test_interpreter PRIVATE cpp23p_interpreter)
  cpp23p_set_warnings(cpp23p_test_interpreter)
  cpp23p_set_sanitizer(cpp23p_test_interpreter)
  add_test(NAME behavioral.interpreter COMMAND cpp23p_test_interpreter)
endif()

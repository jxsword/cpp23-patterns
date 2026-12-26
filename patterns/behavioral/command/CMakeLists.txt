# 自动注册: Command (behavioral)
add_library(cpp23p_command INTERFACE)
add_library(cpp23p::command ALIAS cpp23p_command)
target_include_directories(cpp23p_command INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_command INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_command
    ${CMAKE_SOURCE_DIR}/demos/behavioral/command_demo.cpp)
  target_link_libraries(cpp23p_demo_command PRIVATE cpp23p_command)
  cpp23p_set_warnings(cpp23p_demo_command)
  cpp23p_set_sanitizer(cpp23p_demo_command)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_command
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/command_test.cpp)
  target_link_libraries(cpp23p_test_command PRIVATE cpp23p_command)
  cpp23p_set_warnings(cpp23p_test_command)
  cpp23p_set_sanitizer(cpp23p_test_command)
  add_test(NAME behavioral.command COMMAND cpp23p_test_command)
endif()

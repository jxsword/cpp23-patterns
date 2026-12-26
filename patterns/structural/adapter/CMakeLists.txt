# 自动注册: Adapter (structural)
add_library(cpp23p_adapter INTERFACE)
add_library(cpp23p::adapter ALIAS cpp23p_adapter)
target_include_directories(cpp23p_adapter INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_adapter INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_adapter
    ${CMAKE_SOURCE_DIR}/demos/structural/adapter_demo.cpp)
  target_link_libraries(cpp23p_demo_adapter PRIVATE cpp23p_adapter)
  cpp23p_set_warnings(cpp23p_demo_adapter)
  cpp23p_set_sanitizer(cpp23p_demo_adapter)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_adapter
    ${CMAKE_SOURCE_DIR}/tests/unit/structural/adapter_test.cpp)
  target_link_libraries(cpp23p_test_adapter PRIVATE cpp23p_adapter)
  cpp23p_set_warnings(cpp23p_test_adapter)
  cpp23p_set_sanitizer(cpp23p_test_adapter)
  add_test(NAME structural.adapter COMMAND cpp23p_test_adapter)
endif()

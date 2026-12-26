# 自动注册: Observer (behavioral)
add_library(cpp23p_observer INTERFACE)
add_library(cpp23p::observer ALIAS cpp23p_observer)
target_include_directories(cpp23p_observer INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_observer INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_observer
    ${CMAKE_SOURCE_DIR}/demos/behavioral/observer_demo.cpp)
  target_link_libraries(cpp23p_demo_observer PRIVATE cpp23p_observer)
  cpp23p_set_warnings(cpp23p_demo_observer)
  cpp23p_set_sanitizer(cpp23p_demo_observer)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_observer
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/observer_test.cpp)
  target_link_libraries(cpp23p_test_observer PRIVATE cpp23p_observer)
  cpp23p_set_warnings(cpp23p_test_observer)
  cpp23p_set_sanitizer(cpp23p_test_observer)
  add_test(NAME behavioral.observer COMMAND cpp23p_test_observer)
endif()

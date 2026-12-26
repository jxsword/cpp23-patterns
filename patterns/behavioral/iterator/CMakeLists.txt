# 自动注册: Iterator (behavioral)
add_library(cpp23p_iterator INTERFACE)
add_library(cpp23p::iterator ALIAS cpp23p_iterator)
target_include_directories(cpp23p_iterator INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_iterator INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_iterator
    ${CMAKE_SOURCE_DIR}/demos/behavioral/iterator_demo.cpp)
  target_link_libraries(cpp23p_demo_iterator PRIVATE cpp23p_iterator)
  cpp23p_set_warnings(cpp23p_demo_iterator)
  cpp23p_set_sanitizer(cpp23p_demo_iterator)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_iterator
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/iterator_test.cpp)
  target_link_libraries(cpp23p_test_iterator PRIVATE cpp23p_iterator)
  cpp23p_set_warnings(cpp23p_test_iterator)
  cpp23p_set_sanitizer(cpp23p_test_iterator)
  add_test(NAME behavioral.iterator COMMAND cpp23p_test_iterator)
endif()

# 自动注册: Visitor (behavioral)
add_library(cpp23p_visitor INTERFACE)
add_library(cpp23p::visitor ALIAS cpp23p_visitor)
target_include_directories(cpp23p_visitor INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_visitor INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_visitor
    ${CMAKE_SOURCE_DIR}/demos/behavioral/visitor_demo.cpp)
  target_link_libraries(cpp23p_demo_visitor PRIVATE cpp23p_visitor)
  cpp23p_set_warnings(cpp23p_demo_visitor)
  cpp23p_set_sanitizer(cpp23p_demo_visitor)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_visitor
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/visitor_test.cpp)
  target_link_libraries(cpp23p_test_visitor PRIVATE cpp23p_visitor)
  cpp23p_set_warnings(cpp23p_test_visitor)
  cpp23p_set_sanitizer(cpp23p_test_visitor)
  add_test(NAME behavioral.visitor COMMAND cpp23p_test_visitor)
endif()

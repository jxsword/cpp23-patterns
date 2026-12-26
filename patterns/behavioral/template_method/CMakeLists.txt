# 自动注册: Template Method (behavioral)
add_library(cpp23p_template_method INTERFACE)
add_library(cpp23p::template_method ALIAS cpp23p_template_method)
target_include_directories(cpp23p_template_method INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_template_method INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_template_method
    ${CMAKE_SOURCE_DIR}/demos/behavioral/template_method_demo.cpp)
  target_link_libraries(cpp23p_demo_template_method PRIVATE cpp23p_template_method)
  cpp23p_set_warnings(cpp23p_demo_template_method)
  cpp23p_set_sanitizer(cpp23p_demo_template_method)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_template_method
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/template_method_test.cpp)
  target_link_libraries(cpp23p_test_template_method PRIVATE cpp23p_template_method)
  cpp23p_set_warnings(cpp23p_test_template_method)
  cpp23p_set_sanitizer(cpp23p_test_template_method)
  add_test(NAME behavioral.template_method COMMAND cpp23p_test_template_method)
endif()

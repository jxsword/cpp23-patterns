# 自动注册: Factory Method (creational)
add_library(cpp23p_factory_method INTERFACE)
add_library(cpp23p::factory_method ALIAS cpp23p_factory_method)
target_include_directories(cpp23p_factory_method INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_factory_method INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_factory_method
    ${CMAKE_SOURCE_DIR}/demos/creational/factory_method_demo.cpp)
  target_link_libraries(cpp23p_demo_factory_method PRIVATE cpp23p_factory_method)
  cpp23p_set_warnings(cpp23p_demo_factory_method)
  cpp23p_set_sanitizer(cpp23p_demo_factory_method)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_factory_method
    ${CMAKE_SOURCE_DIR}/tests/unit/creational/factory_method_test.cpp)
  target_link_libraries(cpp23p_test_factory_method PRIVATE cpp23p_factory_method)
  cpp23p_set_warnings(cpp23p_test_factory_method)
  cpp23p_set_sanitizer(cpp23p_test_factory_method)
  add_test(NAME creational.factory_method COMMAND cpp23p_test_factory_method)
endif()

# 自动注册: Abstract Factory (creational)
add_library(cpp23p_abstract_factory INTERFACE)
add_library(cpp23p::abstract_factory ALIAS cpp23p_abstract_factory)
target_include_directories(cpp23p_abstract_factory INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_abstract_factory INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_abstract_factory
    ${CMAKE_SOURCE_DIR}/demos/creational/abstract_factory_demo.cpp)
  target_link_libraries(cpp23p_demo_abstract_factory PRIVATE cpp23p_abstract_factory)
  cpp23p_set_warnings(cpp23p_demo_abstract_factory)
  cpp23p_set_sanitizer(cpp23p_demo_abstract_factory)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_abstract_factory
    ${CMAKE_SOURCE_DIR}/tests/unit/creational/abstract_factory_test.cpp)
  target_link_libraries(cpp23p_test_abstract_factory PRIVATE cpp23p_abstract_factory)
  cpp23p_set_warnings(cpp23p_test_abstract_factory)
  cpp23p_set_sanitizer(cpp23p_test_abstract_factory)
  add_test(NAME creational.abstract_factory COMMAND cpp23p_test_abstract_factory)
endif()

# 自动注册: Singleton (creational)
add_library(cpp23p_singleton INTERFACE)
add_library(cpp23p::singleton ALIAS cpp23p_singleton)
target_include_directories(cpp23p_singleton INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_singleton INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_singleton
    ${CMAKE_SOURCE_DIR}/demos/creational/singleton_demo.cpp)
  target_link_libraries(cpp23p_demo_singleton PRIVATE cpp23p_singleton)
  cpp23p_set_warnings(cpp23p_demo_singleton)
  cpp23p_set_sanitizer(cpp23p_demo_singleton)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_singleton
    ${CMAKE_SOURCE_DIR}/tests/unit/creational/singleton_test.cpp)
  target_link_libraries(cpp23p_test_singleton PRIVATE cpp23p_singleton)
  cpp23p_set_warnings(cpp23p_test_singleton)
  cpp23p_set_sanitizer(cpp23p_test_singleton)
  add_test(NAME creational.singleton COMMAND cpp23p_test_singleton)
endif()

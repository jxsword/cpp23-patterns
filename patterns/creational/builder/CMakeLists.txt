# 自动注册: Builder (creational)
add_library(cpp23p_builder INTERFACE)
add_library(cpp23p::builder ALIAS cpp23p_builder)
target_include_directories(cpp23p_builder INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_builder INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_builder
    ${CMAKE_SOURCE_DIR}/demos/creational/builder_demo.cpp)
  target_link_libraries(cpp23p_demo_builder PRIVATE cpp23p_builder)
  cpp23p_set_warnings(cpp23p_demo_builder)
  cpp23p_set_sanitizer(cpp23p_demo_builder)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_builder
    ${CMAKE_SOURCE_DIR}/tests/unit/creational/builder_test.cpp)
  target_link_libraries(cpp23p_test_builder PRIVATE cpp23p_builder)
  cpp23p_set_warnings(cpp23p_test_builder)
  cpp23p_set_sanitizer(cpp23p_test_builder)
  add_test(NAME creational.builder COMMAND cpp23p_test_builder)
endif()

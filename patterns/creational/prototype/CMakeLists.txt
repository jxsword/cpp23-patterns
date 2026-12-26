# 自动注册: Prototype (creational)
add_library(cpp23p_prototype INTERFACE)
add_library(cpp23p::prototype ALIAS cpp23p_prototype)
target_include_directories(cpp23p_prototype INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_prototype INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_prototype
    ${CMAKE_SOURCE_DIR}/demos/creational/prototype_demo.cpp)
  target_link_libraries(cpp23p_demo_prototype PRIVATE cpp23p_prototype)
  cpp23p_set_warnings(cpp23p_demo_prototype)
  cpp23p_set_sanitizer(cpp23p_demo_prototype)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_prototype
    ${CMAKE_SOURCE_DIR}/tests/unit/creational/prototype_test.cpp)
  target_link_libraries(cpp23p_test_prototype PRIVATE cpp23p_prototype)
  cpp23p_set_warnings(cpp23p_test_prototype)
  cpp23p_set_sanitizer(cpp23p_test_prototype)
  add_test(NAME creational.prototype COMMAND cpp23p_test_prototype)
endif()

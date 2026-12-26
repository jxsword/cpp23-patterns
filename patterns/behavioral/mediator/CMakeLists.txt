# 自动注册: Mediator (behavioral)
add_library(cpp23p_mediator INTERFACE)
add_library(cpp23p::mediator ALIAS cpp23p_mediator)
target_include_directories(cpp23p_mediator INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_mediator INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_mediator
    ${CMAKE_SOURCE_DIR}/demos/behavioral/mediator_demo.cpp)
  target_link_libraries(cpp23p_demo_mediator PRIVATE cpp23p_mediator)
  cpp23p_set_warnings(cpp23p_demo_mediator)
  cpp23p_set_sanitizer(cpp23p_demo_mediator)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_mediator
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/mediator_test.cpp)
  target_link_libraries(cpp23p_test_mediator PRIVATE cpp23p_mediator)
  cpp23p_set_warnings(cpp23p_test_mediator)
  cpp23p_set_sanitizer(cpp23p_test_mediator)
  add_test(NAME behavioral.mediator COMMAND cpp23p_test_mediator)
endif()

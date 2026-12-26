# 自动注册: Memento (behavioral)
add_library(cpp23p_memento INTERFACE)
add_library(cpp23p::memento ALIAS cpp23p_memento)
target_include_directories(cpp23p_memento INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_memento INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_memento
    ${CMAKE_SOURCE_DIR}/demos/behavioral/memento_demo.cpp)
  target_link_libraries(cpp23p_demo_memento PRIVATE cpp23p_memento)
  cpp23p_set_warnings(cpp23p_demo_memento)
  cpp23p_set_sanitizer(cpp23p_demo_memento)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_memento
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/memento_test.cpp)
  target_link_libraries(cpp23p_test_memento PRIVATE cpp23p_memento)
  cpp23p_set_warnings(cpp23p_test_memento)
  cpp23p_set_sanitizer(cpp23p_test_memento)
  add_test(NAME behavioral.memento COMMAND cpp23p_test_memento)
endif()

# 自动注册: Proxy (structural)
add_library(cpp23p_proxy INTERFACE)
add_library(cpp23p::proxy ALIAS cpp23p_proxy)
target_include_directories(cpp23p_proxy INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_proxy INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_proxy
    ${CMAKE_SOURCE_DIR}/demos/structural/proxy_demo.cpp)
  target_link_libraries(cpp23p_demo_proxy PRIVATE cpp23p_proxy)
  cpp23p_set_warnings(cpp23p_demo_proxy)
  cpp23p_set_sanitizer(cpp23p_demo_proxy)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_proxy
    ${CMAKE_SOURCE_DIR}/tests/unit/structural/proxy_test.cpp)
  target_link_libraries(cpp23p_test_proxy PRIVATE cpp23p_proxy)
  cpp23p_set_warnings(cpp23p_test_proxy)
  cpp23p_set_sanitizer(cpp23p_test_proxy)
  add_test(NAME structural.proxy COMMAND cpp23p_test_proxy)
endif()

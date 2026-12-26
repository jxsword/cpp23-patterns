# 自动注册: Chain of Responsibility (behavioral)
add_library(cpp23p_chain_of_responsibility INTERFACE)
add_library(cpp23p::chain_of_responsibility ALIAS cpp23p_chain_of_responsibility)
target_include_directories(cpp23p_chain_of_responsibility INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_chain_of_responsibility INTERFACE cpp23p::util cpp23p::compat)

if(CPP23P_BUILD_DEMOS)
  add_executable(cpp23p_demo_chain_of_responsibility
    ${CMAKE_SOURCE_DIR}/demos/behavioral/chain_of_responsibility_demo.cpp)
  target_link_libraries(cpp23p_demo_chain_of_responsibility PRIVATE cpp23p_chain_of_responsibility)
  cpp23p_set_warnings(cpp23p_demo_chain_of_responsibility)
  cpp23p_set_sanitizer(cpp23p_demo_chain_of_responsibility)
endif()

if(CPP23P_BUILD_TESTS)
  add_executable(cpp23p_test_chain_of_responsibility
    ${CMAKE_SOURCE_DIR}/tests/unit/behavioral/chain_of_responsibility_test.cpp)
  target_link_libraries(cpp23p_test_chain_of_responsibility PRIVATE cpp23p_chain_of_responsibility)
  cpp23p_set_warnings(cpp23p_test_chain_of_responsibility)
  cpp23p_set_sanitizer(cpp23p_test_chain_of_responsibility)
  add_test(NAME behavioral.chain_of_responsibility COMMAND cpp23p_test_chain_of_responsibility)
endif()

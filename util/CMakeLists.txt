add_library(cpp23p_util INTERFACE)
add_library(cpp23p::util ALIAS cpp23p_util)
target_include_directories(cpp23p_util INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_util INTERFACE cpp23p::compat)
target_compile_features(cpp23p_util INTERFACE cxx_std_23)

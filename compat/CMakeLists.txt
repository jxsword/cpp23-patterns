add_library(cpp23p_compat INTERFACE)
add_library(cpp23p::compat ALIAS cpp23p_compat)
target_include_directories(cpp23p_compat INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(cpp23p_compat INTERFACE cxx_std_23)

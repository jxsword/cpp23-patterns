add_library(cpp23p_modules OBJECT)
target_sources(cpp23p_modules PUBLIC
  FILE_SET CXX_MODULES
  BASE_DIRS ${CMAKE_SOURCE_DIR}
  FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp23p.cppm
    ${CMAKE_CURRENT_SOURCE_DIR}/patterns.cppm)
foreach(g creational structural behavioral)
  file(GLOB _parts "${CMAKE_SOURCE_DIR}/patterns/${g}/*/variants/modules.cppm")
  target_sources(cpp23p_modules PUBLIC FILE_SET CXX_MODULES FILES ${_parts})
endforeach()
target_link_libraries(cpp23p_modules PRIVATE cpp23p::util cpp23p::compat)
set_target_properties(cpp23p_modules PROPERTIES CXX_SCAN_FOR_MODULES ON)
target_compile_features(cpp23p_modules PUBLIC cxx_std_23)
cpp23p_set_warnings(cpp23p_modules)

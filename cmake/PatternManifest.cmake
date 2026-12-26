# manifest.json 是模式元数据的唯一事实源；由 tools/gen/gen_all.py 生成并校验索引。
function(cpp23p_register_pattern group pattern)
  set(_manifest "${CMAKE_SOURCE_DIR}/patterns/${group}/${pattern}/manifest.json")
  if(NOT EXISTS "${_manifest}")
    message(FATAL_ERROR "missing manifest: ${_manifest}")
  endif()
  add_subdirectory("${CMAKE_SOURCE_DIR}/patterns/${group}/${pattern}"
                   "${CMAKE_BINARY_DIR}/patterns/${group}/${pattern}")
endfunction()

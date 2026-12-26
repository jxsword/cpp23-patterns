# C++20 命名模块：CMake 3.28+ / Ninja / VS2022+（VS 18 2026 生成器需 CMake 4.2+）
if(NOT (CMAKE_GENERATOR MATCHES "Ninja|Visual Studio"))
  message(WARNING "named modules need Ninja or VS2022+/VS2026; skipping")
  return()
endif()
if(CMAKE_VERSION VERSION_LESS 3.28)
  message(WARNING "CMake 3.28+ required for CXX_MODULES FILE_SET; skipping")
  return()
endif()

cmake_minimum_required(VERSION 3.28)   # Ninja + CXX_MODULES 下限；VS 18 2026 生成器需 4.2+
project(cpp23p LANGUAGES CXX VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES 0 CACHE BOOL "" FORCE)  # 仅模块 target 打开

option(CPP23P_BUILD_MODULES "Build C++ named modules variants" OFF)
option(CPP23P_BUILD_TESTS   "Build unit tests"                 ON)
option(CPP23P_BUILD_DEMOS   "Build runnable demos"            ON)
option(CPP23P_WERROR        "Treat warnings as errors"        ON)
set(CPP23P_SANITIZER "none" CACHE STRING "asan|ubsan|tsan|lsan|none")
option(CPP23P_USE_VCPKG     "Use vcpkg manifest"              OFF)

include(cmake/Warnings.cmake)
include(cmake/Sanitizers.cmake)
include(cmake/FeatureProbe.cmake)
include(cmake/Deps.cmake)
include(cmake/PatternManifest.cmake)

# enable_testing() 必须在各模式目录 add_test() 之前调用，否则 CTestTestfile.cmake 不含用例
if(CPP23P_BUILD_TESTS)
  enable_testing()
endif()

add_subdirectory(compat)
add_subdirectory(util)
add_subdirectory(patterns)
add_subdirectory(demos)
if(CPP23P_BUILD_TESTS)
  add_subdirectory(tests)
endif()
if(CPP23P_BUILD_MODULES)
  include(cmake/ModulesSupport.cmake)
  add_subdirectory(modules)
endif()

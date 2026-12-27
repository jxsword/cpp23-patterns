# -*- coding: utf-8 -*-
"""仓库静态文件模板：构建系统、兼容层、工具层、CI 与工程配置。"""

STATIC = {}

# ---------------- compat 垫片 ----------------
STATIC["compat/include/cpp23p/compat/expected.hpp"] = r'''#pragma once
// 值语义错误通道：C++23 完整 STL 下自动切到 std::expected，否则用最小垫片。
#include <optional>
#include <type_traits>
#include <utility>
#if __has_include(<expected>) && defined(__cpp_lib_expected)
#include <expected>
namespace cpp23p::compat {
template <class T, class E> using expected = std::expected<T, E>;
template <class E> using unexpected_t = std::unexpected<E>;
template <class E> auto unexpected(E e) { return std::unexpected<E>(std::move(e)); }
}  // namespace cpp23p::compat
#else
namespace cpp23p::compat {
template <class E> struct unexpected_t { E err; };
template <class E> auto unexpected(E e) { return unexpected_t<std::decay_t<E>>{std::move(e)}; }
template <class T, class E> class expected {
public:
  expected(T v) : val_(std::move(v)), ok_(true) {}
  expected(unexpected_t<E> u) : err_(std::move(u.err)), ok_(false) {}
  explicit operator bool() const noexcept { return ok_; }
  bool has_value() const noexcept { return ok_; }
  T& operator*() { return *val_; }
  const T& operator*() const { return *val_; }
  T* operator->() { return &*val_; }
  const T* operator->() const { return &*val_; }
  T& value() { return *val_; }
  const T& value() const { return *val_; }
  const E& error() const { return err_; }
private:
  std::optional<T> val_;
  E err_{};
  bool ok_ = false;
};
}  // namespace cpp23p::compat
#endif
'''

STATIC["compat/include/cpp23p/compat/generator.hpp"] = r'''#pragma once
// 惰性序列：std::generator（libstdc++14+/MSVC14.52+）或自写 coroutine generator 垫片。
#include <coroutine>
#include <exception>
#include <iterator>
#include <utility>
#if __has_include(<generator>) && defined(__cpp_lib_generator)
#include <generator>
namespace cpp23p::compat {
template <class T> using generator = std::generator<T>;
}  // namespace cpp23p::compat
#else
namespace cpp23p::compat {
template <class T> class generator {
public:
  struct promise_type {
    T current{};
    std::exception_ptr eptr;
    generator get_return_object() { return generator{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(T v) { current = std::move(v); return {}; }
    void return_void() {}
    void unhandled_exception() { eptr = std::current_exception(); }
  };
  struct iterator {
    std::coroutine_handle<promise_type> h{};
    iterator& operator++() { h.resume(); return *this; }
    T operator*() const { return h.promise().current; }   // 返回拷贝，避免悬挂
    bool operator==(std::default_sentinel_t) const { return !h || h.done(); }
    bool operator!=(std::default_sentinel_t s) const { return !(*this == s); }
  };
  iterator begin() { h_.resume(); return iterator{h_}; }
  std::default_sentinel_t end() { return {}; }
  generator(const generator&) = delete;
  generator& operator=(const generator&) = delete;
  generator(generator&& o) noexcept : h_(std::exchange(o.h_, {})) {}
  ~generator() { if (h_) h_.destroy(); }
private:
  explicit generator(std::coroutine_handle<promise_type> h) : h_(h) {}
  std::coroutine_handle<promise_type> h_{};
};
}  // namespace cpp23p::compat
#endif
'''

STATIC["compat/include/cpp23p/compat/flat_map.hpp"] = r'''#pragma once
// 有序关联容器：std::flat_map（libstdc++15+/MSVC14.51+）或 sorted-vector 垫片。
#include <algorithm>
#include <utility>
#include <vector>
#if __has_include(<flat_map>) && defined(__cpp_lib_flat_map)
#include <flat_map>
namespace cpp23p::compat {
template <class K, class V> using flat_map = std::flat_map<K, V>;
}  // namespace cpp23p::compat
#else
namespace cpp23p::compat {
template <class K, class V> class flat_map {
public:
  V& operator[](const K& k) {
    auto it = std::lower_bound(data_.begin(), data_.end(), k,
      [](const auto& p, const K& key) { return p.first < key; });
    if (it != data_.end() && it->first == k) return it->second;
    return data_.insert(it, {k, V{}})->second;
  }
  std::size_t size() const noexcept { return data_.size(); }
  auto begin() { return data_.begin(); }
  auto end() { return data_.end(); }
private:
  std::vector<std::pair<K, V>> data_;
};
}  // namespace cpp23p::compat
#endif
'''

STATIC["compat/include/cpp23p/compat/mdspan.hpp"] = r'''#pragma once
// 多维非拥有视图：std::mdspan（libstdc++16+/MSVC14.51+）或最小二维垫片。
#include <cstddef>
#include <span>
#if __has_include(<mdspan>) && defined(__cpp_lib_mdspan)
#include <mdspan>
namespace cpp23p::compat {
template <class T, std::size_t R, std::size_t C> using mdspan2 = std::mdspan<T, std::extents<std::size_t, R, C>>;
}  // namespace cpp23p::compat
#else
namespace cpp23p::compat {
template <class T, std::size_t R, std::size_t C> class mdspan2 {
public:
  explicit mdspan2(T* p) : p_(p) {}
  T& operator()(std::size_t r, std::size_t c) const { return p_[r * C + c]; }
  static constexpr std::size_t extent(int d) { return d == 0 ? R : C; }
private:
  T* p_;
};
}  // namespace cpp23p::compat
#endif
'''

STATIC["compat/include/cpp23p/compat/print.hpp"] = r'''#pragma once
// std::print/println（C++23/26）缺失时用 ostream 回退，保持示例零第三方依赖。
#include <iostream>
#include <string>
#include <string_view>
namespace cpp23p::compat {
inline void println(std::string_view s) { std::cout << s << '\n'; }
inline void print(std::string_view fmt, std::string_view arg) {
  auto pos = fmt.find("{}");
  if (pos == std::string_view::npos) { std::cout << fmt; return; }
  std::cout << fmt.substr(0, pos) << arg << fmt.substr(pos + 2);
}
}  // namespace cpp23p::compat
'''

# ---------------- util ----------------
STATIC["util/include/cpp23p/util/concepts.hpp"] = r'''#pragma once
#include <concepts>
#include <string>
namespace cpp23p::util {
template <class T> concept StringLike = std::convertible_to<T, std::string_view>;
template <class T> concept HasRunDemo = requires { { T::run_demo() } -> std::convertible_to<std::string>; };
template <class T, class... A> concept InvocableReturningString = std::invocable<T, A...> &&
  std::convertible_to<std::invoke_result_t<T, A...>, std::string>;
}  // namespace cpp23p::util
'''

STATIC["util/include/cpp23p/util/type_traits.hpp"] = r'''#pragma once
#include <type_traits>
namespace cpp23p::util {
template <class T> using remove_cvref_t = std::remove_cvref_t<T>;
template <class... Ts> struct type_list {};
template <class T> inline constexpr bool always_false_v = false;
}  // namespace cpp23p::util
'''

STATIC["util/include/cpp23p/util/uuid.hpp"] = r'''#pragma once
#include <cstdint>
#include <string>
namespace cpp23p::util {
inline std::string uuid_v4_like(std::uint64_t seed) {
  static constexpr char hex[] = "0123456789abcdef";
  std::string s = "00000000-0000-4000-8000-000000000000";
  for (int i = 0; i < 12; ++i) {
    std::uint64_t x = seed * 6364136223846793005ULL + 1442695040888963407ULL + i;
    s[s.size() - 1 - i] = hex[x & 0xF];
  }
  return s;
}
}  // namespace cpp23p::util
'''

STATIC["util/include/cpp23p/util/assert.hpp"] = r'''#pragma once
#include <stdexcept>
#include <string_view>
namespace cpp23p::util {
inline void require(bool ok, std::string_view msg) {
  if (!ok) throw std::runtime_error(std::string(msg));
}
}  // namespace cpp23p::util
'''

STATIC["util/include/cpp23p/test.hpp"] = r'''#pragma once
// 零依赖 mini 测试框架：CI 中 Catch2 可选，本地/沙盒无需联网即可跑全部测试。
#include <iostream>
#include <string>
namespace cpp23p::test {
inline int& failures() { static int n = 0; return n; }
inline bool contains(const std::string& s, const std::string& sub) {
  return s.find(sub) != std::string::npos;
}
inline void check(bool ok, const char* expr, const char* file, int line) {
  if (!ok) {
    ++failures();
    std::cerr << "CHECK FAILED: " << expr << " @ " << file << ":" << line << '\n';
  }
}
inline int summary() {
  if (failures()) std::cerr << failures() << " check(s) failed\n";
  else std::cout << "all checks passed\n";
  return failures() ? 1 : 0;
}
}  // namespace cpp23p::test
#define CPP23P_CHECK(x) cpp23p::test::check(static_cast<bool>(x), #x, __FILE__, __LINE__)
'''

# ---------------- CMake ----------------
STATIC["CMakeLists.txt"] = r'''cmake_minimum_required(VERSION 3.28)   # Ninja + CXX_MODULES 下限；VS 18 2026 生成器需 4.2+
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
'''

STATIC["cmake/Warnings.cmake"] = r'''function(cpp23p_set_warnings tgt)
  if(MSVC)
    target_compile_options(${tgt} PRIVATE /utf-8 /W4 /permissive- /w44265 /w44287)
    if(CPP23P_WERROR)
      target_compile_options(${tgt} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${tgt} PRIVATE
      -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor -Wold-style-cast
      -Wcast-align -Wunused -Woverloaded-virtual -Wnull-dereference
      -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough)
    if(CPP23P_WERROR)
      target_compile_options(${tgt} PRIVATE -Werror)
    endif()
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
      target_compile_options(${tgt} PRIVATE -Wmisleading-indentation -Wduplicated-cond)
      target_compile_options(${tgt} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fcoroutines>)
    endif()
  endif()
endfunction()
'''

STATIC["cmake/Sanitizers.cmake"] = r'''function(cpp23p_set_sanitizer tgt)
  if(CPP23P_SANITIZER STREQUAL "none" OR MSVC)
    return()
  endif()
  set(f "")
  if(CPP23P_SANITIZER STREQUAL "asan")
    set(f "-fsanitize=address;-fno-omit-frame-pointer")
  elseif(CPP23P_SANITIZER STREQUAL "ubsan")
    set(f "-fsanitize=undefined")
  elseif(CPP23P_SANITIZER STREQUAL "tsan")
    set(f "-fsanitize=thread")
  elseif(CPP23P_SANITIZER STREQUAL "lsan")
    set(f "-fsanitize=leak")
  endif()
  if(f)
    target_compile_options(${tgt} PRIVATE ${f})
    target_link_options(${tgt} PRIVATE ${f})
  endif()
endfunction()
'''

STATIC["cmake/FeatureProbe.cmake"] = r'''include(CheckCXXSourceCompiles)
set(_saved_flags "${CMAKE_REQUIRED_FLAGS}")
if(MSVC)
  set(CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS} /std:c++23")
else()
  set(CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS} -std=c++23")
endif()
check_cxx_source_compiles("
  #include <generator>
  std::generator<int> f(){ co_yield 1; }
  int main(){}" CPP23P_HAS_GENERATOR)
check_cxx_source_compiles("
  #include <flat_map>
  int main(){ std::flat_map<int,int> m; }" CPP23P_HAS_FLAT_MAP)
check_cxx_source_compiles("
  #include <mdspan>
  int main(){ int a[4]{}; std::mdspan<int,std::extents<size_t,2,2>> s(a); }" CPP23P_HAS_MDSPAN)
check_cxx_source_compiles("
  #include <expected>
  int main(){ std::expected<int,int> e{1}; (void)e; }" CPP23P_HAS_EXPECTED)
check_cxx_source_compiles("
  struct S{ template<class Self> void f(this Self&&){} };
  int main(){ S s; s.f(); }" CPP23P_HAS_DEDUCING_THIS)
set(CMAKE_REQUIRED_FLAGS "${_saved_flags}")
foreach(_p GENERATOR FLAT_MAP MDSPAN EXPECTED DEDUCING_THIS)
  if(NOT CPP23P_HAS_${_p})
    set(CPP23P_HAS_${_p} 0)
  endif()
endforeach()
message(STATUS "cpp23p probes: generator=${CPP23P_HAS_GENERATOR} flat_map=${CPP23P_HAS_FLAT_MAP} "
               "mdspan=${CPP23P_HAS_MDSPAN} expected=${CPP23P_HAS_EXPECTED} deducing_this=${CPP23P_HAS_DEDUCING_THIS}")
'''

STATIC["cmake/Deps.cmake"] = r'''# 运行时零依赖；Catch2 v3 可选（离线时用 util/include/cpp23p/test.hpp 的 mini 框架）。
option(CPP23P_USE_CATCH2 "Use Catch2 v3 via FetchContent" OFF)
if(CPP23P_USE_CATCH2 AND CPP23P_BUILD_TESTS)
  include(FetchContent)
  FetchContent_Declare(Catch2 GIT_REPOSITORY https://github.com/catchorg/Catch2.git GIT_TAG v3.7.1)
  FetchContent_MakeAvailable(Catch2)
endif()
if(CPP23P_USE_VCPKG)
  message(STATUS "vcpkg manifest mode: vcpkg.json")
endif()
'''

STATIC["cmake/ModulesSupport.cmake"] = r'''# C++20 命名模块：CMake 3.28+ / Ninja / VS2022+（VS 18 2026 生成器需 CMake 4.2+）
if(NOT (CMAKE_GENERATOR MATCHES "Ninja|Visual Studio"))
  message(WARNING "named modules need Ninja or VS2022+/VS2026; skipping")
  return()
endif()
if(CMAKE_VERSION VERSION_LESS 3.28)
  message(WARNING "CMake 3.28+ required for CXX_MODULES FILE_SET; skipping")
  return()
endif()
'''

STATIC["cmake/PatternManifest.cmake"] = r'''# manifest.json 是模式元数据的唯一事实源；由 tools/gen/gen_all.py 生成并校验索引。
function(cpp23p_register_pattern group pattern)
  set(_manifest "${CMAKE_SOURCE_DIR}/patterns/${group}/${pattern}/manifest.json")
  if(NOT EXISTS "${_manifest}")
    message(FATAL_ERROR "missing manifest: ${_manifest}")
  endif()
  add_subdirectory("${CMAKE_SOURCE_DIR}/patterns/${group}/${pattern}"
                   "${CMAKE_BINARY_DIR}/patterns/${group}/${pattern}")
endfunction()
'''

STATIC["compat/CMakeLists.txt"] = r'''add_library(cpp23p_compat INTERFACE)
add_library(cpp23p::compat ALIAS cpp23p_compat)
target_include_directories(cpp23p_compat INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(cpp23p_compat INTERFACE cxx_std_23)
'''

STATIC["util/CMakeLists.txt"] = r'''add_library(cpp23p_util INTERFACE)
add_library(cpp23p::util ALIAS cpp23p_util)
target_include_directories(cpp23p_util INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(cpp23p_util INTERFACE cpp23p::compat)
target_compile_features(cpp23p_util INTERFACE cxx_std_23)
'''

STATIC["patterns/CMakeLists.txt"] = r'''add_subdirectory(creational)
add_subdirectory(structural)
add_subdirectory(behavioral)
'''

STATIC["demos/CMakeLists.txt"] = r'''# demo 可执行文件由各模式目录的 CMakeLists.txt 注册（cpp23p_demo_<pattern>）。
'''

STATIC["tests/CMakeLists.txt"] = r'''# 单元测试由各模式目录的 CMakeLists.txt 注册，并 add_test() 到 ctest。
'''

STATIC["modules/CMakeLists.txt"] = r'''add_library(cpp23p_modules OBJECT)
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
'''

STATIC["modules/cpp23p.cppm"] = r'''module;
#include <string>
export module cpp23p;
export import :patterns;
'''

STATIC["modules/patterns.cppm"] = r'''module;
#include <string>
export module cpp23p:patterns;
export namespace cpp23p {
inline std::string library_name() { return "cpp23-patterns"; }
}
'''

STATIC["CMakePresets.json"] = r'''{
  "$schema": "https://cmake.org/cmake/help/latest/_downloads/schema.json",
  "version": 10,
  "$comment": "Ninja 为主生成器；VS 18 2026 生成器需 CMake 4.2+，见 docs/BUILD_GUIDE.md",
  "cmakeMinimumRequired": {"major": 3, "minor": 28, "patch": 0},
  "configurePresets": [
    {"name": "ci-debug", "displayName": "Debug + Werror", "generator": "Ninja",
     "binaryDir": "${sourceDir}/build/debug",
     "cacheVariables": {"CMAKE_BUILD_TYPE": "Debug", "CPP23P_WERROR": "ON", "CPP23P_BUILD_TESTS": "ON"}},
    {"name": "ci-release", "displayName": "Release + Werror", "generator": "Ninja",
     "binaryDir": "${sourceDir}/build/release",
     "cacheVariables": {"CMAKE_BUILD_TYPE": "Release", "CPP23P_WERROR": "ON"}},
    {"name": "ci-modules", "displayName": "Named modules (gated)", "generator": "Ninja",
     "binaryDir": "${sourceDir}/build/modules",
     "cacheVariables": {"CPP23P_BUILD_MODULES": "ON"}},
    {"name": "ci-asan", "displayName": "ASan", "generator": "Ninja",
     "binaryDir": "${sourceDir}/build/asan",
     "cacheVariables": {"CMAKE_BUILD_TYPE": "Debug", "CPP23P_SANITIZER": "asan"}}
  ],
  "buildPresets": [
    {"name": "ci-debug", "configurePreset": "ci-debug"},
    {"name": "ci-release", "configurePreset": "ci-release"},
    {"name": "ci-modules", "configurePreset": "ci-modules"},
    {"name": "ci-asan", "configurePreset": "ci-asan"}
  ],
  "testPresets": [
    {"name": "ci-debug", "configurePreset": "ci-debug", "output": {"outputOnFailure": true}}
  ]
}
'''

STATIC[".clang-format"] = r'''BasedOnStyle: LLVM
IndentWidth: 2
ColumnLimit: 100
NamespaceIndentation: None
SortIncludes: CaseSensitive
AllowShortFunctionsOnASingleLine: Empty
PointerAlignment: Right
'''

STATIC[".clang-tidy"] = r'''Checks: >
  bugprone-*,clang-analyzer-*,modernize-*,performance-*,readability-*,
  -modernize-use-trailing-return-type,-readability-identifier-length
WarningsAsErrors: ''
HeaderFilterRegex: '.*/cpp23p/.*'
'''

STATIC[".gitattributes"] = r'''* text=auto eol=lf
*.cpp text eol=lf
*.hpp text eol=lf
*.cppm text eol=lf
*.md text eol=lf
*.puml text eol=lf
*.mmd text eol=lf
*.png binary
'''

STATIC["vcpkg.json"] = r'''{
  "name": "cpp23-patterns",
  "version-string": "0.1.0",
  "dependencies": ["catch2"]
}
'''

STATIC[".github/workflows/ci-ubuntu.yml"] = r'''name: CI Ubuntu

on:
  push:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  pull_request:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  workflow_dispatch:
  workflow_call:

permissions:
  contents: read

jobs:
  build:
    name: ubuntu-26.04 (${{ matrix.compiler }}, ${{ matrix.preset }})
    runs-on: ubuntu-26.04
    strategy:
      fail-fast: false
      matrix:
        compiler: [g++, clang++]
        preset: [debug, release]
    steps:
      - uses: actions/checkout@v4

      - name: Ensure toolchain (Linux)
        run: |
          if ! command -v ninja >/dev/null 2>&1 || ! command -v g++ >/dev/null 2>&1 || ! command -v clang++ >/dev/null 2>&1; then
            sudo apt-get update
            sudo apt-get install -y --no-install-recommends ninja-build g++ clang
          fi
          ${COMPILER} --version
          cmake --version
          ninja --version
        env:
          COMPILER: ${{ matrix.compiler }}

      - name: Configure
        run: cmake --preset ci-${{ matrix.preset }} -DCMAKE_CXX_COMPILER=${{ matrix.compiler }}

      - name: Build
        run: cmake --build --preset ci-${{ matrix.preset }}

      - name: Test
        run: ctest --test-dir build/${{ matrix.preset }} --output-on-failure

      - name: Sample demo
        if: matrix.preset == 'debug' && matrix.compiler == 'g++'
        run: ./build/debug/patterns/creational/singleton/cpp23p_demo_singleton
'''

STATIC[".github/workflows/ci-windows.yml"] = r'''name: CI Windows

on:
  push:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  pull_request:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  workflow_dispatch:
  workflow_call:

permissions:
  contents: read

jobs:
  build:
    name: windows-2025-vs2026 (MSVC x64, ${{ matrix.preset }})
    runs-on: windows-2025-vs2026
    strategy:
      fail-fast: false
      matrix:
        preset: [debug, release]
    steps:
      - uses: actions/checkout@v4

      - name: Setup VS 2026 x64 Developer Environment
        shell: pwsh
        run: |
          $ErrorActionPreference = 'Stop'
          $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
          $vsPath = & $vswhere -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
          if (-not $vsPath) { throw "Visual Studio with C++ x64 tools not found" }
          Write-Host "VS Path: $vsPath"

          $vcvars = Join-Path $vsPath "VC\Auxiliary\Build\vcvars64.bat"
          if (-not (Test-Path $vcvars)) { throw "vcvars64.bat not found at $vcvars" }

          $before = @{}
          Get-ChildItem Env: | ForEach-Object { $before[$_.Name.ToUpperInvariant()] = $_.Value }

          $lines = & cmd.exe /c "`"$vcvars`" >nul && set"
          if ($LASTEXITCODE -ne 0) { throw "vcvars64.bat failed with exit code $LASTEXITCODE" }

          $utf8NoBom = [System.Text.UTF8Encoding]::new($false)
          foreach ($line in $lines) {
            if ($line -match '^([A-Za-z_][A-Za-z0-9_()\[\]\. -]*)=(.*)$') {
              $name = $matches[1]
              $val  = $matches[2]
              if ($name -ieq 'PATH') {
                $seen = @{}
                foreach ($p in ($val -split ';')) {
                  $p = $p.Trim().Trim('"')
                  if ($p -and -not $seen.ContainsKey($p.ToUpperInvariant())) {
                    $seen[$p.ToUpperInvariant()] = $true
                    [System.IO.File]::AppendAllText($env:GITHUB_PATH, "$p`n", $utf8NoBom)
                  }
                }
              } elseif ($before[$name.ToUpperInvariant()] -ne $val) {
                [System.IO.File]::AppendAllText($env:GITHUB_ENV, "$name=$val`n", $utf8NoBom)
              }
            }
          }

      - name: Ensure Ninja and print toolchain
        shell: pwsh
        run: |
          if (-not (Get-Command ninja -ErrorAction SilentlyContinue)) {
            choco install ninja -y --no-progress
          }
          where.exe cl
          where.exe link
          cmd.exe /c "cl 2>&1"
          cmake --version
          ninja --version

      - name: Configure
        shell: pwsh
        run: cmake --preset ci-${{ matrix.preset }}

      - name: Build
        shell: pwsh
        run: cmake --build --preset ci-${{ matrix.preset }}

      - name: Test
        shell: pwsh
        run: ctest --test-dir build/${{ matrix.preset }} --output-on-failure

      - name: Sample demo
        if: matrix.preset == 'debug'
        shell: pwsh
        run: .\build\debug\patterns\creational\singleton\cpp23p_demo_singleton.exe
'''

STATIC[".github/workflows/ci-macos.yml"] = r'''name: CI macOS

on:
  push:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  pull_request:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  workflow_dispatch:
  workflow_call:

permissions:
  contents: read

jobs:
  build:
    name: macos-latest (Apple Clang, ${{ matrix.preset }})
    runs-on: macos-latest
    strategy:
      fail-fast: false
      matrix:
        preset: [debug, release]
    steps:
      - uses: actions/checkout@v4

      - name: Ensure toolchain (macOS)
        run: |
          if ! command -v ninja >/dev/null 2>&1; then
            brew install ninja
          fi
          clang++ --version
          cmake --version
          ninja --version

      - name: Configure
        run: cmake --preset ci-${{ matrix.preset }}

      - name: Build
        run: cmake --build --preset ci-${{ matrix.preset }}

      - name: Test
        run: ctest --test-dir build/${{ matrix.preset }} --output-on-failure

      - name: Sample demo
        if: matrix.preset == 'debug'
        run: ./build/debug/patterns/creational/singleton/cpp23p_demo_singleton
'''

STATIC[".github/workflows/ci.yml"] = r'''name: CI All

on:
  workflow_dispatch:
  workflow_call:

permissions:
  contents: read

jobs:
  ubuntu:
    name: Ubuntu (ubuntu-26.04)
    uses: ./.github/workflows/ci-ubuntu.yml

  windows:
    name: Windows (windows-2025-vs2026)
    uses: ./.github/workflows/ci-windows.yml

  macos:
    name: macOS (macos-latest)
    uses: ./.github/workflows/ci-macos.yml
'''

STATIC[".github/workflows/sanitizers.yml"] = r'''name: Sanitizers

on:
  push:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  pull_request:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  workflow_dispatch:
    inputs:
      target:
        description: 'Target platform for sanitizers'
        required: true
        default: 'all'
        type: choice
        options:
          - all
          - ubuntu
          - macos

permissions:
  contents: read

jobs:
  asan-ubuntu:
    name: ASan (ubuntu-26.04)
    if: ${{ github.event_name != 'workflow_dispatch' || inputs.target == 'all' || inputs.target == 'ubuntu' }}
    runs-on: ubuntu-26.04
    steps:
      - uses: actions/checkout@v4
      - name: Ensure toolchain (Linux)
        run: |
          if ! command -v ninja >/dev/null 2>&1 || ! command -v g++ >/dev/null 2>&1; then
            sudo apt-get update
            sudo apt-get install -y --no-install-recommends ninja-build g++
          fi
          g++ --version
          cmake --version
          ninja --version
      - name: Configure
        run: cmake --preset ci-asan
      - name: Build
        run: cmake --build --preset ci-asan
      - name: Test
        run: ctest --test-dir build/asan --output-on-failure

  ubsan-ubuntu:
    name: UBSan (ubuntu-26.04)
    if: ${{ github.event_name != 'workflow_dispatch' || inputs.target == 'all' || inputs.target == 'ubuntu' }}
    runs-on: ubuntu-26.04
    steps:
      - uses: actions/checkout@v4
      - name: Ensure toolchain (Linux)
        run: |
          if ! command -v ninja >/dev/null 2>&1 || ! command -v g++ >/dev/null 2>&1; then
            sudo apt-get update
            sudo apt-get install -y --no-install-recommends ninja-build g++
          fi
          g++ --version
      - name: Configure
        run: cmake --preset ci-debug -B build/ubsan -DCPP23P_SANITIZER=ubsan
      - name: Build
        run: cmake --build build/ubsan
      - name: Test
        run: ctest --test-dir build/ubsan --output-on-failure

  asan-macos:
    name: ASan (macos-latest)
    if: ${{ github.event_name != 'workflow_dispatch' || inputs.target == 'all' || inputs.target == 'macos' }}
    runs-on: macos-latest
    steps:
      - uses: actions/checkout@v4
      - name: Ensure toolchain (macOS)
        run: |
          if ! command -v ninja >/dev/null 2>&1; then
            brew install ninja
          fi
          clang++ --version
          cmake --version
          ninja --version
      - name: Configure
        run: cmake --preset ci-asan
      - name: Build
        run: cmake --build --preset ci-asan
      - name: Test
        run: ctest --test-dir build/asan --output-on-failure
'''

STATIC[".github/workflows/coverage.yml"] = r'''name: Coverage

on:
  push:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  workflow_dispatch:

permissions:
  contents: read

jobs:
  cov:
    name: coverage (ubuntu-26.04)
    runs-on: ubuntu-26.04
    steps:
      - uses: actions/checkout@v4

      - name: Ensure toolchain and gcovr
        run: |
          if ! command -v ninja >/dev/null 2>&1 || ! command -v g++ >/dev/null 2>&1 || ! command -v gcovr >/dev/null 2>&1; then
            sudo apt-get update
            sudo apt-get install -y --no-install-recommends ninja-build g++ gcovr
          fi
          g++ --version
          cmake --version
          ninja --version
          gcovr --version

      - name: Configure
        run: >
          cmake -S . -B build/cov -G Ninja
          -DCMAKE_BUILD_TYPE=Debug
          -DCMAKE_CXX_FLAGS=--coverage

      - name: Build
        run: cmake --build build/cov

      - name: Test
        run: ctest --test-dir build/cov --output-on-failure

      - name: Generate coverage summary
        run: |
          gcovr -r . build/cov \
            --filter 'patterns/' --filter 'compat/' --filter 'util/' \
            --exclude '.*variants/(classic|concepts|crtp|ranges|coroutine|value_semantics)\.hpp$' \
            --print-summary --txt coverage.txt
          cat coverage.txt

      - name: Upload coverage report
        uses: actions/upload-artifact@v4
        with:
          name: coverage-report
          path: coverage.txt
'''

STATIC[".github/workflows/clang-tidy.yml"] = r'''name: Clang-Tidy

on:
  pull_request:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  workflow_dispatch:

permissions:
  contents: read

jobs:
  tidy:
    name: clang-tidy (ubuntu-26.04)
    runs-on: ubuntu-26.04
    steps:
      - uses: actions/checkout@v4
        with:
          fetch-depth: 0

      - name: Ensure toolchain (Linux)
        run: |
          if ! command -v ninja >/dev/null 2>&1 || ! command -v clang-tidy >/dev/null 2>&1; then
            sudo apt-get update
            sudo apt-get install -y --no-install-recommends ninja-build clang-tidy
          fi
          clang-tidy --version
          cmake --version
          ninja --version

      - name: Configure
        run: cmake --preset ci-debug -B build/tidy -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

      - name: Run clang-tidy
        run: |
          files=""
          if git rev-parse --verify origin/main >/dev/null 2>&1; then
            files=$(git diff --name-only --diff-filter=ACM origin/main...HEAD -- '*.cpp' || true)
          fi
          if [ -z "$files" ]; then
            files=$(find demos tests/unit -name '*.cpp' | sort)
          fi
          echo "Analyzing files:"
          echo "$files"
          echo "$files" | xargs -r clang-tidy -p build/tidy
'''

STATIC[".github/workflows/modules.yml"] = r'''name: Named Modules

on:
  push:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  pull_request:
    branches: [main]
    paths-ignore:
      - '**/*.md'
      - 'docs/**'
      - 'ADR/**'
      - 'LICENSE'
      - '.gitignore'
      - '.gitattributes'
  workflow_dispatch:
    inputs:
      target:
        description: 'Target platform to build named modules'
        required: true
        default: 'all'
        type: choice
        options:
          - all
          - ubuntu
          - windows
          - macos

permissions:
  contents: read

jobs:
  ubuntu:
    name: modules (ubuntu-26.04)
    if: ${{ github.event_name != 'workflow_dispatch' || inputs.target == 'all' || inputs.target == 'ubuntu' }}
    runs-on: ubuntu-26.04
    steps:
      - uses: actions/checkout@v4
      - name: Ensure toolchain (Linux)
        run: |
          if ! command -v ninja >/dev/null 2>&1 || ! command -v g++ >/dev/null 2>&1; then
            sudo apt-get update
            sudo apt-get install -y --no-install-recommends ninja-build g++
          fi
          g++ --version
          cmake --version
          ninja --version
      - name: Configure
        run: cmake --preset ci-modules
      - name: Build
        run: cmake --build --preset ci-modules
      - name: Test
        run: ctest --test-dir build/modules --output-on-failure

  windows:
    name: modules (windows-2025-vs2026)
    if: ${{ github.event_name != 'workflow_dispatch' || inputs.target == 'all' || inputs.target == 'windows' }}
    runs-on: windows-2025-vs2026
    steps:
      - uses: actions/checkout@v4
      - name: Setup VS 2026 x64 Developer Environment
        shell: pwsh
        run: |
          $ErrorActionPreference = 'Stop'
          $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
          $vsPath = & $vswhere -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
          if (-not $vsPath) { throw "Visual Studio with C++ x64 tools not found" }
          $vcvars = Join-Path $vsPath "VC\Auxiliary\Build\vcvars64.bat"
          $before = @{}
          Get-ChildItem Env: | ForEach-Object { $before[$_.Name.ToUpperInvariant()] = $_.Value }
          $lines = & cmd.exe /c "`"$vcvars`" >nul && set"
          if ($LASTEXITCODE -ne 0) { throw "vcvars64.bat failed with exit code $LASTEXITCODE" }
          $utf8NoBom = [System.Text.UTF8Encoding]::new($false)
          foreach ($line in $lines) {
            if ($line -match '^([A-Za-z_][A-Za-z0-9_()\[\]\. -]*)=(.*)$') {
              $name = $matches[1]
              $val  = $matches[2]
              if ($name -ieq 'PATH') {
                $seen = @{}
                foreach ($p in ($val -split ';')) {
                  $p = $p.Trim().Trim('"')
                  if ($p -and -not $seen.ContainsKey($p.ToUpperInvariant())) {
                    $seen[$p.ToUpperInvariant()] = $true
                    [System.IO.File]::AppendAllText($env:GITHUB_PATH, "$p`n", $utf8NoBom)
                  }
                }
              } elseif ($before[$name.ToUpperInvariant()] -ne $val) {
                [System.IO.File]::AppendAllText($env:GITHUB_ENV, "$name=$val`n", $utf8NoBom)
              }
            }
          }
      - name: Ensure Ninja
        shell: pwsh
        run: |
          if (-not (Get-Command ninja -ErrorAction SilentlyContinue)) {
            choco install ninja -y --no-progress
          }
          cmd.exe /c "cl 2>&1"
          cmake --version
          ninja --version
      - name: Configure
        shell: pwsh
        run: cmake --preset ci-modules
      - name: Build
        shell: pwsh
        run: cmake --build --preset ci-modules
      - name: Test
        shell: pwsh
        run: ctest --test-dir build/modules --output-on-failure

  macos:
    name: modules (macos-latest)
    if: ${{ github.event_name != 'workflow_dispatch' || inputs.target == 'all' || inputs.target == 'macos' }}
    runs-on: macos-latest
    steps:
      - uses: actions/checkout@v4
      - name: Ensure toolchain (macOS LLVM for C++ modules)
        run: |
          if ! command -v ninja >/dev/null 2>&1; then
            brew install ninja
          fi
          if [ ! -x "$(brew --prefix llvm)/bin/clang++" ]; then
            brew install llvm
          fi
          LLVM_PREFIX="$(brew --prefix llvm)"
          echo "${LLVM_PREFIX}/bin" >> "$GITHUB_PATH"
          echo "LLVM_PREFIX=${LLVM_PREFIX}" >> "$GITHUB_ENV"
          "${LLVM_PREFIX}/bin/clang++" --version
          "${LLVM_PREFIX}/bin/clang-scan-deps" --version
          cmake --version
          ninja --version
      - name: Configure
        run: >
          cmake --preset ci-modules
          -DCMAKE_CXX_COMPILER="${LLVM_PREFIX}/bin/clang++"
          -DCMAKE_EXE_LINKER_FLAGS="-Wl,-rpath,${LLVM_PREFIX}/lib"
      - name: Build
        run: cmake --build --preset ci-modules
      - name: Test
        run: ctest --test-dir build/modules --output-on-failure
'''

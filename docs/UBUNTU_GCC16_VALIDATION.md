# Ubuntu / GCC 16.2 实测验证汇总

> 工具链来源：Ubuntu 官方二进制 `.deb`（腾讯云 Ubuntu 镜像 `pool/main/g/gcc-16/`），`dpkg-deb -x` 解包成 sysroot，
> 配合同镜像的 `libc6 2.42` / `libc6-dev` / `linux-libc-dev` 与 `patchelf 0.9` 重定向 interpreter/rpath；
> **未从源码编译 GCC**，未使用 sudo/apt，未改动宿主系统库。

- 编译器：`x86_64-linux-gnu-g++-16 (Ubuntu 16.2.0-9ubuntu1) 16.2.0`
- 构建系统：CMake 4.2.3（同为镜像二进制）、Unix Makefiles、3 核并行
- 语言开关：`-std=c++23 --sysroot=<toolchain>/root -fno-use-linker-plugin`
- 严格警告：`-Wall -Wextra -Wpedantic -Werror -Wshadow -Wnon-virtual-dtor -Wold-style-cast -Wcast-align -Wunused -Woverloaded-virtual -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough -Wmisleading-indentation -Wduplicated-cond`

| 验证项 | 命令 | 结果 |
|---|---|---|
| C++23 特性探针 | `cmake -S . -B build/cmake-gcc16` | generator / flat_map / mdspan / expected / deducing_this 全部 Success |
| 合并 TU 语法 | `USE_PCH=1 python tools/verify.py` | **24/24**（23 模式 TU + 1 core TU，覆盖 138 变体头 + 23 推荐入口） |
| demo + test 构建运行 | 同上 | **46/46**（161 行 demo 输出、299 条断言），443.2s |
| CMake 全量构建 | `cmake --build build/cmake-gcc16 -j3` | **46 个可执行目标全部产出**（23 demo + 23 test），0 错误 |
| CTest 单元测试 | `ctest --test-dir build/cmake-gcc16 --output-on-failure` | **23/23 通过**，17.63s |
| 命名模块接口 | `python tools/verify_modules.py` | **25/25**（23 个 `modules.cppm` + 2 个聚合模块），BMI 入 `gcm.cache/`，778.4s |

修复记录：`Sanitizers.cmake` 同行多命令语法错、模块接口内层重复 `export`、
`composite`/`mediator` 聚合初始化缺字段、`strategy` C 风格转换、`visitor` 成员遮蔽，
以及顶层 `enable_testing()` 位置导致 CTest 未注册用例。

**仍待 CI 覆盖**：Clang19 / MSVC 14.52 三编译器矩阵、Windows/macOS 平台、
sanitizer / 覆盖率 / clang-tidy 流水线；本机只验证了 GCC 16.2 单一路径。

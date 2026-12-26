# 命名模块变体编译验证报告

- 编译器：`x86_64-linux-gnu-g++-16 (Ubuntu 16.2.0-9ubuntu1) 16.2.0`
- 开关：`-std=c++23 --sysroot=/data/workspace/toolchain/root -fno-use-linker-plugin -fmodules-ts -Ibuild/verify/inc`
- 模式模块接口：**23/23** 编译通过
- 聚合模块（含分区 `cpp23p:patterns`）：**2/2** 编译通过
- 合计：**25/25**，BMI 输出到 `gcm.cache/`，目标文件到 `build/verify/modules/`
- 失败明细：0

> 该验证只做模块接口编译（BMI 生成），不做跨模块 import 链接；
> CMake 目标 `cpp23p_modules` 的 `FILE_SET CXX_MODULES` 由 `CPP23P_BUILD_MODULES` 门控，见 `docs/MODULES_GUIDE.md`。

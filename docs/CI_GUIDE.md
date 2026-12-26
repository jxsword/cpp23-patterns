# CI 策略

```mermaid
flowchart LR
    P["push / PR"] --> CI["ci.yml 3 平台 × Debug/Release"]
    P --> SAN["sanitizers.yml asan/ubsan"]
    P --> COV["coverage.yml 行覆盖 ≥85%"]
    P --> TIDY["clang-tidy.yml 增量扫描"]
    P --> MOD["modules.yml 命名模块"]
    CI --> R["全部绿才合入 main"]
    SAN --> R; COV --> R; TIDY --> R; MOD --> R
```

| 流水线 | 任务 |
|---|---|
| `ci.yml` | ubuntu-24.04（gcc-14 / clang-19）、windows-latest（MSVC 14.52）、macos-15（Xcode16），Debug+Release |
| `sanitizers.yml` | asan+ubsan（tsan 独立、与 asan 互斥），ASan 在 MSVC 14.52 亦可用 |
| `coverage.yml` | GCC + `--coverage` + gcovr，阈值行覆盖 ≥ 85% |
| `clang-tidy.yml` | 基于 `compile_commands.json` 对 PR 增量文件扫描；clang-format-diff 校验格式 |
| `modules.yml` | `CPP23P_BUILD_MODULES=ON` 验证 23 个 `modules.cppm` |

Windows runner 需预装 VS 2026 与 MSVC 14.52 组件；CI 用 `_MSC_VER`/`MSVC_TOOLSET_VERSION` 断言 1952/145，避免误装旧工具集。

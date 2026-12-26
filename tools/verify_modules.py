# -*- coding: utf-8 -*-
"""编译验证全部命名模块变体（23 个 patterns/*/*/variants/modules.cppm + 2 个聚合模块）。

用法（与 verify.py 同一套工具链注入）：
  CXX=... STD=-std=c++23 EXTRA_FLAGS="--sysroot=... -fno-use-linker-plugin" \
  python tools/verify_modules.py
环境变量 MODULE_INC 指定聚合 include 目录（默认 build/verify/inc）。
"""
import concurrent.futures as cf
import glob
import os
import shlex
import subprocess
import time

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
os.chdir(ROOT)
CXX = os.environ.get("CXX", "g++")
STD = os.environ.get("STD", "-std=c++23")
EXTRA = shlex.split(os.environ.get("EXTRA_FLAGS", ""))
INC = os.environ.get("MODULE_INC", "build/verify/inc")
OUT = os.path.join(ROOT, "build", "verify", "modules")
os.makedirs(OUT, exist_ok=True)
# GCC 命名模块把 BMI 写到 gcm.cache；每个模块名唯一，可并行编译
CMD = [CXX, STD] + EXTRA + ["-fmodules-ts", "-I" + INC, "-x", "c++"]


def compile_one(src):
    name = os.path.basename(os.path.dirname(os.path.dirname(src))) + "_" + os.path.basename(src).replace(".cppm", "")
    obj = os.path.join(OUT, name + ".o")
    r = subprocess.run(CMD + ["-c", src, "-o", obj], cwd=ROOT, capture_output=True, text=True, timeout=600)
    return os.path.relpath(src, ROOT), r


def main():
    t0 = time.time()
    files = sorted(glob.glob("patterns/*/*/variants/modules.cppm"))
    # 聚合模块有分区依赖，单独按序编译
    ordered = ["modules/patterns.cppm", "modules/cpp23p.cppm"]
    print(f"module interfaces: {len(files)} pattern + {len(ordered)} aggregate", flush=True)
    done = [0]
    def wrap(s):
        r = compile_one(s)
        done[0] += 1
        print(f"  {done[0]}/{len(files)} {r[0]} {'OK' if r[1].returncode==0 else 'FAIL'}", flush=True)
        return r
    with cf.ThreadPoolExecutor(max_workers=3) as ex:
        res = list(ex.map(wrap, files))
    agg = []
    for s in ordered:
        r = compile_one(s)[1]
        agg.append((s, r))
        print(f"  aggregate {s} {'OK' if r.returncode==0 else 'FAIL'}", flush=True)
        if r.returncode:
            print(r.stderr[-1200:], flush=True)
    bad = [(p, r.stderr[-1500:]) for p, r in res if r.returncode != 0]
    bad += [(p, r.stderr[-1500:]) for p, r in agg if r.returncode != 0]
    total = len(files) + len(ordered)
    print(f"module compile: {total - len(bad)}/{total} passed, elapsed {round(time.time()-t0,1)}s", flush=True)
    for p, m in bad:
        print(f"  FAIL {p}\n{m}\n", flush=True)
    with open("docs/MODULE_VERIFICATION_REPORT.md", "w", encoding="utf-8") as f:
        f.write(f"""# 命名模块变体编译验证报告

- 编译器：`{subprocess.run([CXX,'--version'],capture_output=True,text=True).stdout.splitlines()[0]}`
- 开关：`{STD} {' '.join(EXTRA)} -fmodules-ts -I{INC}`
- 模式模块接口：**{len(files) - sum(1 for p,_ in bad if 'patterns/' in p)}/{len(files)}** 编译通过
- 聚合模块（含分区 `cpp23p:patterns`）：**{sum(1 for _,r in agg if r.returncode==0)}/{len(ordered)}** 编译通过
- 合计：**{total - len(bad)}/{total}**，BMI 输出到 `gcm.cache/`，目标文件到 `build/verify/modules/`
- 失败明细：{len(bad)}

> 该验证只做模块接口编译（BMI 生成），不做跨模块 import 链接；
> CMake 目标 `cpp23p_modules` 的 `FILE_SET CXX_MODULES` 由 `CPP23P_BUILD_MODULES` 门控，见 `docs/MODULES_GUIDE.md`。
""")
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())

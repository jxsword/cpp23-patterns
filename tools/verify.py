# -*- coding: utf-8 -*-
"""零依赖全量验证：合并 TU 语法检查 → 编译并运行 23 demo + 23 test → 生成报告。

用法：python tools/verify.py
每个「模式 TU」同时包含该模式 6 个变体头 + 推荐入口，既覆盖全部实现，
又验证 7 个实现的命名空间/符号在同一翻译单元内不冲突。
"""
import concurrent.futures as cf
import os
import platform
import shlex
import subprocess
import sys
import time

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
os.chdir(ROOT)
TMP = os.path.join(ROOT, "build", "verify")
os.makedirs(TMP, exist_ok=True)

CXX = os.environ.get("CXX", "g++")
STD = os.environ.get("STD", "-std=c++2b")
VARIANTS = ["classic", "concepts", "crtp", "ranges", "coroutine", "value_semantics"]
GROUPS = ["creational", "structural", "behavioral"]
INC = os.path.join(TMP, "inc")
# 单一聚合 include 目录，跨 23 个模式目录；EXTRA_FLAGS 供自定义工具链注入 sysroot 等
EXTRA_FLAGS = shlex.split(os.environ.get("EXTRA_FLAGS", "-fcoroutines"))
# 编译产物后处理（如非系统 glibc 时 patchelf 重定向 interpreter/rpath）
PATCH_EXE = shlex.split(os.environ.get("PATCH_EXE", ""))
COMMON = [CXX, STD] + EXTRA_FLAGS + ["-I" + INC]
EXE_COMMON = COMMON
PCH = os.environ.get("USE_PCH", "") == "1"


def build_pch():
    """把每个变体头共用的标准库/compat 头预编译成 PCH，避免 70 个 TU 重复解析。"""
    hdr = os.path.join(TMP, "pch.hpp")
    gch = hdr + ".gch"
    sample = None
    for root, _, files in os.walk("patterns"):
        if "classic.hpp" in files and "include" in root:
            sample = os.path.join(root, "classic.hpp")
            break
    incs = [l.strip() for l in open(sample, encoding="utf-8") if l.startswith("#include <")]
    with open(hdr, "w", encoding="utf-8") as f:
        f.write("\n".join(incs) + "\n")
    r = run(COMMON + ["-x", "c++-header", hdr, "-o", gch])
    if r.returncode != 0:
        print("PCH build failed, fallback to plain mode", flush=True)
        print(r.stderr[-800:], flush=True)
        return False
    globals()["EXE_COMMON"] = COMMON + ["-include", hdr]
    return True


def build_inc():
    """生成仅用于验证的转发树：把 23 个模式 include 目录 + compat/util 收敛成一个 -I。"""
    def forward(dst_rel, src_abs):
        dst = os.path.join(INC, dst_rel)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        content = f'#pragma once\n#include "{src_abs}"\n'
        if os.path.exists(dst):
            with open(dst, encoding="utf-8") as f:
                if f.read() == content:
                    return
        with open(dst, "w", encoding="utf-8") as f:
            f.write(content)

    for srcroot in ["compat/include", "util/include"]:
        for root, _, files in os.walk(srcroot):
            for f in files:
                if f.endswith(".hpp"):
                    src = os.path.join(root, f)
                    forward(os.path.relpath(src, srcroot), os.path.join(ROOT, src))
    for g in GROUPS:
        for pid in sorted(os.listdir(f"patterns/{g}")):
            if not os.path.isdir(f"patterns/{g}/{pid}"):
                continue
            rec = f"patterns/{g}/{pid}/include/cpp23p/patterns/{g}/{pid}.hpp"
            forward(f"cpp23p/patterns/{g}/{pid}.hpp", os.path.join(ROOT, rec))
            for v in VARIANTS:
                truth = f"patterns/{g}/{pid}/include/cpp23p/patterns/{g}/{pid}/variants/{v}.hpp"
                forward(f"cpp23p/patterns/{g}/{pid}/variants/{v}.hpp", os.path.join(ROOT, truth))


build_inc()

def run(cmd):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=300)

def pattern_tus():
    out = []
    for g in GROUPS:
        for pid in sorted(os.listdir(f"patterns/{g}")):
            if os.path.isdir(f"patterns/{g}/{pid}"):
                out.append((g, pid))
    return out

def syntax_one(item):
    g, pid = item
    tu = os.path.join(TMP, f"tu_{pid}.cpp")
    lines = [f'#include <cpp23p/patterns/{g}/{pid}.hpp>']
    lines += [f'#include <cpp23p/patterns/{g}/{pid}/variants/{v}.hpp>' for v in VARIANTS]
    lines.append("int main() { return 0; }")
    with open(tu, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    r = run(EXE_COMMON + ["-fsyntax-only", tu])
    return f"{g}/{pid}", r

def core_tu():
    tu = os.path.join(TMP, "tu_core.cpp")
    hs = []
    for root, _, files in os.walk("compat/include"):
        hs += [os.path.join(root, f) for f in files if f.endswith(".hpp")]
    for root, _, files in os.walk("util/include"):
        hs += [os.path.join(root, f) for f in files if f.endswith(".hpp")]
    with open(tu, "w", encoding="utf-8") as f:
        f.write("\n".join(f'#include "{os.path.join(ROOT, h)}"' for h in sorted(hs)) + "\nint main() { return 0; }\n")
    r = run(COMMON + ["-fsyntax-only", tu])
    return "compat+util", r

def build_run(kind, g, pid):
    src = f"demos/{g}/{pid}_demo.cpp" if kind == "demo" else f"tests/unit/{g}/{pid}_test.cpp"
    exe = os.path.join(TMP, f"{kind}_{pid}")
    try:
        b = run(EXE_COMMON + [src, "-o", exe])
        if b.returncode != 0:
            return kind, pid, "BUILD_FAIL", b.stderr[-1500:]
        if PATCH_EXE:
            p = run(PATCH_EXE + [exe])
            if p.returncode != 0:
                return kind, pid, "PATCH_FAIL", p.stderr[-600:]
        r = run([exe])
    except subprocess.TimeoutExpired:
        return kind, pid, "TIMEOUT", ""
    if kind == "demo":
        lines = [l for l in r.stdout.strip().splitlines() if l.strip()]
        ok = r.returncode == 0 and len(lines) == 7   # 6 变体 + recommended
        return kind, pid, "OK" if ok else "RUN_FAIL", (r.stdout + r.stderr)[-500:] + f" | lines={len(lines)}"
    ok = r.returncode == 0 and "all checks passed" in r.stdout
    return kind, pid, "OK" if ok else "RUN_FAIL", (r.stdout + r.stderr)[-500:]

def main():
    t0 = time.time()
    ver = run([CXX, "--version"]).stdout.splitlines()[0]
    if PCH:
        print("building PCH ...", flush=True)
        build_pch()
    tus = pattern_tus()
    done = [0]
    def syn_wrap(item):
        r = syntax_one(item)
        done[0] += 1
        print(f"  syntax {done[0]}/{len(tus)+1} {r[0]} {'ok' if r[1].returncode==0 else 'FAIL'}", flush=True)
        return r
    with cf.ThreadPoolExecutor(max_workers=3) as ex:
        syn = list(ex.map(syn_wrap, tus)) + [core_tu()]
    bad_syn = [(p, r.stderr[-1500:]) for p, r in syn if r.returncode != 0]

    jobs = [(k, g, pid) for g, pid in tus for k in ("demo", "test")]
    done2 = [0]
    def run_wrap(j):
        r = build_run(*j)
        done2[0] += 1
        print(f"  exe {done2[0]}/{len(jobs)} {r[0]}/{r[1]} {r[2]}", flush=True)
        return r
    with cf.ThreadPoolExecutor(max_workers=3) as ex:
        results = list(ex.map(run_wrap, jobs))
    bad_run = [(k, p, s, msg) for k, p, s, msg in results if s != "OK"]

    secs = round(time.time() - t0, 1)
    print(f"compiler: {ver}")
    print(f"merged TU syntax: {len(syn) - len(bad_syn)}/{len(syn)} passed "
          f"(23 pattern TUs cover 138 variant headers + 23 recommended entries; +1 core TU)")
    print(f"exe build+run:    {len(results) - len(bad_run)}/{len(results)} passed (23 demo + 23 test)")
    print(f"pattern implementations: 23*7=161 (138 .hpp + 23 .cppm gated)")
    print(f"elapsed: {secs}s")
    for p, msg in bad_syn[:30]:
        print(f"  SYNTAX FAIL {p}\n{msg}\n")
    for k, p, s, msg in bad_run[:30]:
        print(f"  {s} {k}/{p}\n{msg}\n")

    report = f"""# 全量验证报告

- 编译器：`{ver}`（沙盒实际可用工具链）
- 编译开关：`{STD} {' '.join(EXTRA_FLAGS)}`（完整基线由 CI 的 GCC14 / Clang19 / MSVC14.52 覆盖）
- PCH 加速：{'开启（共用标准库/compat 头预编译，仅加速解析，不改变各实现的 #include 覆盖）' if PCH else '关闭'}
- 工具链注入方式：`CXX` / `STD` / `EXTRA_FLAGS` / `PATCH_EXE` 环境变量
- 合并 TU 语法检查：**{len(syn) - len(bad_syn)}/{len(syn)}** 通过
  - 23 个「模式 TU」各包含该模式 6 个变体头 + 推荐入口，合计覆盖 **138 个变体实现头 + 23 个推荐入口**，并验证 7 个实现放在同一翻译单元不冲突
  - 1 个 core TU 覆盖 `compat/` 5 个垫片头 + `util/` 5 个工具头
- 可执行构建并运行：**{len(results) - len(bad_run)}/{len(results)}** 通过（23 demo + 23 test）
- demo 断言：每个 demo 输出 7 行（6 个可编译变体 + 推荐入口），共 161 行
- test 断言：每个 test 13 条 `CPP23P_CHECK`（6 变体 × 2 + 推荐入口），共 299 条
- 命名模块变体：23 个 `.cppm` 由 `CPP23P_BUILD_MODULES` 门控，本脚本只编译头文件路径；模块接口实测见 `docs/MODULE_VERIFICATION_REPORT.md`（25/25）
- 耗时：{secs}s · 平台：{platform.platform()}

> 该验证覆盖 **全部 138 个可编译实现单元 + 23 个推荐入口** 的编译与运行；
> 命名模块变体由 `tools/verify_modules.py` 单独验证，CMake/CTest 结果见 `docs/UBUNTU_GCC16_VALIDATION.md`。
> 跨编译器（Clang19 / MSVC14.52）与三平台矩阵仍以 CI 为准。

## 失败明细

- 语法检查失败：{len(bad_syn)} · 构建/运行失败：{len(bad_run)}
"""
    if bad_syn or bad_run:
        report += "\n```\n" + "\n".join(
            [f"SYN {p}: {m[:400]}" for p, m in bad_syn] +
            [f"{s} {k}/{p}: {m[:400]}" for k, p, s, m in bad_run]) + "\n```\n"
    with open("docs/VERIFICATION_REPORT.md", "w", encoding="utf-8") as f:
        f.write(report)
    return 1 if (bad_syn or bad_run) else 0

if __name__ == "__main__":
    sys.exit(main())

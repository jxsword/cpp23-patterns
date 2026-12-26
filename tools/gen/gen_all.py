# -*- coding: utf-8 -*-
"""manifest 驱动的仓库生成器：一次性产出全部模式实现、demo、测试、图与文档。

用法：python tools/gen/gen_all.py
幂等：重复执行结果一致；新增模式只需改 data_<group>.py 并重跑。
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)

import data_creational, data_structural, data_behavioral  # noqa: E402
import variant_templates as VT  # noqa: E402
import project_templates as PT  # noqa: E402
import doc_templates as DT  # noqa: E402

PATTERNS = data_creational.PATTERNS + data_structural.PATTERNS + data_behavioral.PATTERNS
GROUPS = ["creational", "structural", "behavioral"]

written = []


def put(rel, content):
    path = os.path.join(ROOT, rel)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    written.append(rel)
    if os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            if f.read() == content:
                return   # 幂等且不扰动构建系统看到的 mtime
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(content)


def main():
    # 1) 静态工程文件与全局文档
    for rel, content in PT.STATIC.items():
        put(rel, content)
    for rel, content in DT.DOCS.items():
        put(rel, content)

    # 2) 每模式 7 个实现单元 + 配套文件
    for pat in PATTERNS:
        g, pid = pat["group"], pat["id"]
        base = f"patterns/{g}/{pid}"
        puml = VT.plantuml_diagram(pat)
        mmd = VT.mermaid_diagram(pat)
        put(f"{base}/diagram.puml", puml)
        put(f"{base}/diagram.mmd", mmd)
        put(f"{base}/manifest.json", VT.manifest_json(pat))
        put(f"{base}/README.md", VT.pattern_readme({**pat, "_puml": puml, "_mmd": mmd}))
        put(f"{base}/CMakeLists.txt", VT.pattern_cmake(pat))
        put(f"{base}/include/cpp23p/patterns/{g}/{pid}.hpp", VT.recommended_header(pat))
        for v in VT.BUILDABLE:
            truth = f"{base}/include/cpp23p/patterns/{g}/{pid}/variants/{v}.hpp"
            put(truth, VT.variant_header(pat, v, pat[v]))
            # 规划文档约定的 variants/<variant>.hpp 作为转发头，真身在可安装的 include 树内
            put(f"{base}/variants/{v}.hpp",
                f"#pragma once\n"
                f"// 规划路径转发头；实现真身: include/cpp23p/patterns/{g}/{pid}/variants/{v}.hpp\n"
                f"#include <cpp23p/patterns/{g}/{pid}/variants/{v}.hpp>\n")
        put(f"{base}/variants/modules.cppm", VT.module_interface(pat, pat["modules"]))
        put(f"demos/{g}/{pid}_demo.cpp", VT.demo_cpp(pat))
        put(f"tests/unit/{g}/{pid}_test.cpp", VT.test_cpp(pat))

    # 3) 分组 CMakeLists
    for g in GROUPS:
        subs = [p["id"] for p in PATTERNS if p["group"] == g]
        body = f"# {g}: {len(subs)} 模式，每模式 7 实现单元\n"
        body += "\n".join(f"cpp23p_register_pattern({g} {s})" for s in subs) + "\n"
        put(f"patterns/{g}/CMakeLists.txt", body)

    # 4) 动态文档（索引 / 全量清单 / 矩阵图）
    for rel, content in DT.dynamic_docs(PATTERNS).items():
        put(rel, content)

    # 5) 生成清单（供 verify.py 与审计）
    put("tools/gen/generated_files.json", json.dumps(sorted(written), ensure_ascii=False, indent=1) + "\n")

    headers = sum(1 for r in written if r.endswith(".hpp"))
    cppms = sum(1 for r in written if r.endswith(".cppm"))
    print(f"patterns={len(PATTERNS)} implementations={len(PATTERNS)*7} "
          f"headers(.hpp)={headers} modules(.cppm)={cppms} files_written={len(written)}")
    print("groups:", {g: sum(1 for p in PATTERNS if p["group"] == g) for g in GROUPS})


if __name__ == "__main__":
    main()

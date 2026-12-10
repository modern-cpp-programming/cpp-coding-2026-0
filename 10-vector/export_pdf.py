#!/usr/bin/env python3
"""Export 10-vector sources (C++ files and headers) to individual PDFs and merge them in README order."""

import subprocess
import tempfile
import os
from pathlib import Path

BASE = Path(r"D:\Courses\cpp\cpp-coding-2026-0\10-vector")
PDF_DIR = BASE / "pdf"
PDF_DIR.mkdir(exist_ok=True)

# Order as they appear in the README table (document order of the lecture)
SOURCE_FILES = [
    "std-vector-tour.cpp",
    "mini-vector-basic.h",
    "mini-vector-basic.cpp",
    "mini-vector-capacity.h",
    "mini-vector-capacity.cpp",
    "noexcept-move.cpp",
    "std-vector-push-emplace.cpp",
    "mini-vector-push-emplace.h",
    "mini-vector-push-emplace.cpp",
    "mini-vector-iterator.h",
    "mini-vector-iterator.cpp",
    "mini-vector.h",
    "mini-vector-template.cpp",
    "rational.h",
    "rational-print.h",
    "rational-print.cpp",
    "rational-demo.cpp",
    "mini-vector-decl.h",
    "mini-vector-def.cpp",
    "rational-link-error.cpp",
    "mini-vector-extern.h",
    "mini-vector-explicit.cpp",
    "explicit-main.cpp",
    "span-demo.cpp",
]


def source_to_pdf(src_path: Path, pdf_path: Path) -> None:
    code = src_path.read_text(encoding="utf-8")
    title = src_path.name
    md_content = f"---\ntitle: {title}\n---\n\n```cpp\n{code}\n```\n"
    with tempfile.NamedTemporaryFile(mode="w", suffix=".md", delete=False, encoding="utf-8") as f:
        f.write(md_content)
        md_path = f.name
    try:
        cmd = [
            "pandoc", md_path, "-o", str(pdf_path),
            "--syntax-highlighting=tango",
            "-V", "geometry:margin=1in",
            "-V", "fontsize=11pt",
            "--pdf-engine=xelatex",
            "-V", "CJKmainfont=Microsoft YaHei",
        ]
        result = subprocess.run(cmd, capture_output=True, text=True)
        if result.returncode != 0:
            print(f"ERROR {src_path.name}: {result.stderr[:300]}")
        else:
            print(f"  OK: {pdf_path.name}")
    finally:
        os.unlink(md_path)


pdf_paths = []
print("Generating individual PDFs...")
for fname in SOURCE_FILES:
    src_path = BASE / fname
    stem = Path(fname).stem
    pdf_name = f"{stem}-h.pdf" if Path(fname).suffix == ".h" else f"{stem}.pdf"
    pdf_path = PDF_DIR / pdf_name
    if not src_path.exists():
        print(f"  SKIP: {fname}")
        continue
    source_to_pdf(src_path, pdf_path)
    pdf_paths.append(pdf_path)

print("\nMerging PDFs...")
merged = PDF_DIR / "10-vector.pdf"
subprocess.run(["pdfunite"] + [str(p) for p in pdf_paths] + [str(merged)], check=True)
print(f"  OK: {merged.name}")
print("\nDone!")

#!/usr/bin/env python3
"""Export 6-function .cpp files to individual PDFs and merge them in README order."""

import subprocess
import tempfile
import os
from pathlib import Path

BASE = Path(r"D:\Courses\cpp\cpp-coding-2026-0\6-function")
PDF_DIR = BASE / "pdf"
PDF_DIR.mkdir(exist_ok=True)

# Order as they appear in the lecture wiki (same as README table)
CPP_FILES = [
    "is-leap-year-function.cpp",
    "leap-declaration.cpp",
    "is-prime-function.cpp",
    "print-pyramid-function.cpp",
    "print-pyramid-overload-function.cpp",
    "selection-sort-min-index-function.cpp",
    "swap-values-wrong.cpp",
    "swap-values-ref-function.cpp",
    "selection-sort-functions.cpp",
    "is-palindrome-value-function.cpp",
    "benchmark-pass-by-value.cpp",
    "is-palindrome-ref-function.cpp",
    "binary-search-c-array-function.cpp",
    "binary-search-array-function.cpp",
    "binary-search-vector-function.cpp",
    "binary-search-span-function.cpp",
    "selection-sort-span-function.cpp",
]


def cpp_to_pdf(cpp_path: Path, pdf_path: Path) -> None:
    code = cpp_path.read_text(encoding="utf-8")
    title = cpp_path.name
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
            print(f"ERROR {cpp_path.name}: {result.stderr[:400]}")
        else:
            print(f"  OK: {pdf_path.name}")
    finally:
        os.unlink(md_path)


pdf_paths = []
print("Generating individual PDFs...")
for fname in CPP_FILES:
    cpp_path = BASE / fname
    pdf_path = PDF_DIR / (Path(fname).stem + ".pdf")
    if not cpp_path.exists():
        print(f"  SKIP: {fname}")
        continue
    cpp_to_pdf(cpp_path, pdf_path)
    pdf_paths.append(pdf_path)

print("\nMerging PDFs...")
merged = PDF_DIR / "6-function.pdf"
subprocess.run(["pdfunite"] + [str(p) for p in pdf_paths] + [str(merged)], check=True)
print(f"  OK: {merged.name}")
print(f"\nTotal individual PDFs: {len(pdf_paths)}")

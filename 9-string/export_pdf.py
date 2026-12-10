#!/usr/bin/env python3
"""Export 9-string sources (C++ files and headers) to individual PDFs and merge them in README order."""

import subprocess
import tempfile
import os
from pathlib import Path

BASE = Path(r"D:\Courses\cpp\cpp-coding-2026-0\9-string")
PDF_DIR = BASE / "pdf"
PDF_DIR.mkdir(exist_ok=True)

# Order as they appear in the README table (document order of the lecture)
SOURCE_FILES = [
    "string-value-semantics.cpp",
    "tiny-string-alloc.cpp",
    "tiny-string-dtor.cpp",
    "tiny-string-copy.cpp",
    "tiny-string-assign.cpp",
    "pt-param-copy.cpp",
    "tiny-string-copy-cost.cpp",
    "swap-copy.cpp",
    "tiny-string-return.cpp",
    "tiny-string-move-cost.cpp",
    "swap-move.cpp",
    "tiny-string-return-move.cpp",
    "tiny-string-move.h",
    "chat-message-zero.cpp",
    "tiny-string-index.cpp",
    "string-assign.cpp",
    "string-append.cpp",
    "string-append-char-trap.cpp",
    "string-stream.cpp",
    "tiny-string-stream.cpp",
    "string-compare.cpp",
    "string-literal.cpp",
    "string-literal-overload.cpp",
    "tiny-string-literal.cpp",
    "field-ref.cpp",
    "field-own.cpp",
    "print-text-copy.cpp",
    "print-text-ref.cpp",
    "print-text-view.cpp",
    "field-view.cpp",
    "string-view-dangling.cpp",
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
merged = PDF_DIR / "9-string.pdf"
subprocess.run(["pdfunite"] + [str(p) for p in pdf_paths] + [str(merged)], check=True)
print(f"  OK: {merged.name}")
print("\nDone!")

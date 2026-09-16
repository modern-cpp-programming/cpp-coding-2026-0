#!/usr/bin/env python3
"""Export .cpp files to individual PDFs and merge them in wiki order."""

import subprocess
import tempfile
import os
from pathlib import Path

BASE = Path(r"D:\Courses\cpp\cpp-coding-2026-0\1-types-io")
PDF_DIR = BASE / "pdf"
PDF_DIR.mkdir(exist_ok=True)

# Order as they appear in the C++ lecture wiki
CPP_FILES = [
    "circle.cpp",
    "sphere.cpp",
    "circle-format.cpp",
    "sphere-format.cpp",
    "format-error.cpp",
    "admin.cpp",
    "admin-cin.cpp",
    "ub-uninitialized-value.cpp",
]

def cpp_to_pdf(cpp_path: Path, pdf_path: Path) -> None:
    """Convert a .cpp file to a syntax-highlighted PDF via pandoc + pdflatex."""
    code = cpp_path.read_text(encoding="utf-8")
    title = cpp_path.name

    # Wrap code in a markdown document with title and fenced code block
    md_content = f"---\ntitle: {title}\n---\n\n```cpp\n{code}\n```\n"

    with tempfile.NamedTemporaryFile(
        mode="w", suffix=".md", delete=False, encoding="utf-8"
    ) as f:
        f.write(md_content)
        md_path = f.name

    try:
        cmd = [
            "pandoc",
            md_path,
            "-o", str(pdf_path),
            "--syntax-highlighting=tango",
            "-V", "geometry:margin=1in",
            "-V", "fontsize=11pt",
            "--pdf-engine=xelatex",
            "-V", "CJKmainfont=Microsoft YaHei",
        ]
        result = subprocess.run(cmd, capture_output=True, text=True)
        if result.returncode != 0:
            print(f"ERROR converting {cpp_path.name}:")
            print(result.stderr)
        else:
            print(f"  OK: {pdf_path.name}")
    finally:
        os.unlink(md_path)

def main():
    pdf_paths = []
    print("Generating individual PDFs...")
    for fname in CPP_FILES:
        cpp_path = BASE / fname
        pdf_path = PDF_DIR / (Path(fname).stem + ".pdf")
        if not cpp_path.exists():
            print(f"  SKIP (not found): {fname}")
            continue
        cpp_to_pdf(cpp_path, pdf_path)
        pdf_paths.append(pdf_path)

    print("\nMerging PDFs...")
    merged_path = PDF_DIR / "1-types-io.pdf"
    cmd = ["pdfunite"] + [str(p) for p in pdf_paths] + [str(merged_path)]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"ERROR merging: {result.stderr}")
    else:
        print(f"  OK: {merged_path.name}")

    print("\nDone!")

if __name__ == "__main__":
    main()

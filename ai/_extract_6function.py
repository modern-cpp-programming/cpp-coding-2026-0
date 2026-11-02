# -*- coding: utf-8 -*-
"""Extract complete runnable C++ programs from the fetched 6-function lecture markdown."""
import json
import io
import re
import os

SRC = r"D:\Courses\cpp\cpp-coding-2026-0\ai\_fetch_6function.md"
OUT = r"D:\Courses\cpp\cpp-coding-2026-0\6-function"

with io.open(SRC, "r", encoding="utf-8") as f:
    data = json.load(f)

content = data["data"]["document"]["content"]

# Code blocks are fenced with ```C++ ... ``` (the fetch marks lang as C++).
# In markdown output they appear as ```C++\n...\n```. Split by fences.
pattern = re.compile(r"```C\+\+\s*\n(.*?)```", re.DOTALL)
blocks = pattern.findall(content)
print("total C++ code blocks:", len(blocks))

os.makedirs(OUT, exist_ok=True)

files = []
for b in blocks:
    m = re.match(r"// File:\s*([\w.\-]+\.cpp)", b)
    if m:
        fname = m.group(1)
        files.append(fname)
        with io.open(os.path.join(OUT, fname), "w", encoding="utf-8", newline="") as f:
            f.write(b)
        print("wrote:", fname)

print("total files:", len(files))

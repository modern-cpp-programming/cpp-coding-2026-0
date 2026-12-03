# -*- coding: utf-8 -*-
import json, io, re

with io.open(r"D:\Courses\cpp\cpp-coding-2026-0\ai\_fx2.xml", "r", encoding="utf-8") as f:
    data = json.load(f)
content = data["data"]["document"]["content"]
print("revision:", data["data"]["document"]["revision_id"])

ids = [
    "doxcnTzHdZHrQkr7BTxSvDC3HWe",  # swap-values-wrong
    "doxcnrMZeMif91LG0WVFKcnBwnC",  # swap-values-ref
    "doxcniU8vt3PvQoxg4XxVQo9cbg",  # bs-c-array
    "doxcnWHGUMBWAhPYdrqKRc5Pu8g",  # bs-array
    "doxcnEjsE1EHDgAFX1uypbzJMIb",  # bs-vector
    "doxcnDYEnyfQRnrNjffHReZw7cc",  # bs-span
]
for bid in ids:
    m = re.search(r'<pre id="%s"[^>]*>.*?</pre>' % bid, content, re.DOTALL)
    if not m:
        print(bid, ": NOT FOUND")
        continue
    body = m.group(0)
    has_format = "#include &lt;format&gt;" in body
    print(bid, ": format-included =", has_format)

for pat in ["The index of 34 is 8", "The index of 34 is 2",
            "c_array: 8", "std_array: 8", "std_vector: 8",
            "c_array: 2", "std_array: 2", "std_vector: 2"]:
    c = content.count(pat)
    if c:
        print("count", pat, "=", c)

# -*- coding: utf-8 -*-
import json, io, re

with io.open(r"D:\Courses\cpp\cpp-coding-2026-0\ai\_fx4.xml", "r", encoding="utf-8") as f:
    data = json.load(f)
content = data["data"]["document"]["content"]
print("revision:", data["data"]["document"]["revision_id"])

print("\n--- 1) six blocks have #include <format> ---")
six = {
    "swap-values-wrong.cpp": None,
    "swap-values-ref-function.cpp": None,
    "binary-search-c-array-function.cpp": None,
    "binary-search-array-function.cpp": None,
    "binary-search-vector-function.cpp": None,
    "binary-search-span-function.cpp": None,
}
for m in re.finditer(r'<pre id="([^"]+)"([^>]*)>(.*?)</pre>', content, re.DOTALL):
    bid, attrs, body = m.group(1), m.group(2), m.group(3)
    capm = re.search(r'caption="([^"]*)"', attrs)
    cap = capm.group(1).replace("&#xA;", "") if capm else ""
    if cap in six:
        six[cap] = ("#include &lt;format&gt;" in body, bid)
for cap, val in six.items():
    print(f"  {cap}: {val}")

print("\n--- 2) sample outputs ---")
for pat in ["The index of 34 is 8", "The index of 34 is 2",
            "c_array: 8", "std_array: 8", "std_vector: 8",
            "c_array: 2", "std_array: 2", "std_vector: 2"]:
    c = content.count(pat)
    if c:
        print("  count", repr(pat), "=", c)

print("\n--- 3) revision entries ---")
seg = content[content.find("修订记录"):]
print("  last 2 li:")
for li in re.findall(r"<li[^>]*>(.*?)</li>", seg, re.DOTALL)[-2:]:
    txt = li.replace("<br/>", " ").replace("&lt;", "<").replace("&gt;", ">")
    txt = re.sub(r"<[^>]+>", "", txt)
    print("   -", txt[:120])

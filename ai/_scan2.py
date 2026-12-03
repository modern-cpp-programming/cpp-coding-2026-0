# -*- coding: utf-8 -*-
import json, io, re

with io.open(r"D:\Courses\cpp\cpp-coding-2026-0\ai\_fx2.xml", "r", encoding="utf-8") as f:
    data = json.load(f)
content = data["data"]["document"]["content"]

# Find all pre blocks with their captions and check includes
for m in re.finditer(r'<pre id="([^"]+)"([^>]*)>(.*?)</pre>', content, re.DOTALL):
    bid, attrs, body = m.group(1), m.group(2), m.group(3)
    capm = re.search(r'caption="([^"]*)"', attrs)
    cap = capm.group(1) if capm else ""
    if cap and (".cpp" in cap or "样例输出" in cap or "样例输入" in cap):
        has_format = "#include &lt;format&gt;" in body
        bs34 = re.findall(r"The index of 34 is (\d)", body)
        carr = re.findall(r"c_array: (\d)", body)
        note = []
        if bs34:
            note.append("bs34=" + ",".join(bs34))
        if carr:
            note.append("carr=" + ",".join(carr))
        print(bid, "|", cap.replace("&#xA;", ""), "| format:", has_format, "|", " ".join(note))

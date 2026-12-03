# -*- coding: utf-8 -*-
"""Repair two corrupted blocks (ref, bs-c-array) using their CURRENT block ids,
content taken from the ORIGINAL fetch. Then run sample-output str_replace."""
import json
import io
import re
import subprocess

URL = "https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc"

with io.open(r"D:\Courses\cpp\cpp-coding-2026-0\ai\_fx.xml", "r", encoding="utf-8") as f:
    orig = json.load(f)["data"]["document"]["content"]
with io.open(r"D:\Courses\cpp\cpp-coding-2026-0\ai\_fx2.xml", "r", encoding="utf-8") as f:
    cur = json.load(f)["data"]["document"]["content"]

# original block id -> (current block id, include old, include new)
repairs = {
    "doxcnrMZeMif91LG0WVFKcnBwnC": (  # swap-values-ref-function.cpp
        "doxcn3NbDkGXG7kTO538hMJOZFb", "#include &lt;iostream&gt;",
        "#include &lt;format&gt;<br/>#include &lt;iostream&gt;"),
    "doxcniU8vt3PvQoxg4XxVQo9cbg": (  # binary-search-c-array-function.cpp
        "doxcnJH5IKz778dc58gm53GlPNb", "#include &lt;iostream&gt;",
        "#include &lt;format&gt;<br/>#include &lt;iostream&gt;"),
}


def extract_pre(content, bid):
    m = re.search(r'<pre id="%s"[^>]*>.*?</pre>' % bid, content, re.DOTALL)
    if not m:
        raise RuntimeError(f"block {bid} not found")
    return m.group(0)


def build_pre(full_pre, old_inc, new_inc):
    m = re.match(r'<pre id="[^"]+"([^>]*)>(.*)</pre>', full_pre, re.DOTALL)
    attrs, body = m.group(1), m.group(2)
    if old_inc not in body:
        raise RuntimeError(f"include pattern not found in {old_inc}")
    body = body.replace(old_inc, new_inc, 1)
    return f"<pre{attrs}>{body}</pre>"


for orig_bid, (cur_bid, old_inc, new_inc) in repairs.items():
    full_pre = extract_pre(orig, orig_bid)
    new_pre = build_pre(full_pre, old_inc, new_inc)
    # sanity: the new content must NOT be the wrong program
    assert "swap-values-wrong" not in new_pre.split("caption=")[1][:200], "wrong content?"
    r = subprocess.run(
        ["lark-cli", "docs", "+update", "--doc", URL, "--command", "block_replace",
         "--block-id", cur_bid, "--content", new_pre, "--as", "user"],
        capture_output=True, text=True, encoding="utf-8", errors="replace")
    print(f"repair {orig_bid} (cur {cur_bid}): rc={r.returncode}")
    if r.returncode != 0:
        print("  stdout:", r.stdout[:600])
        print("  stderr:", r.stderr[:600])

# --- Part B: str_replace for sample outputs ---
print("=== sample output str_replace ===")
for pattern, repl in [
    ("The index of 34 is 8", "The index of 34 is 2"),
    ("c_array: 8", "c_array: 2"),
    ("std_array: 8", "std_array: 2"),
    ("std_vector: 8", "std_vector: 2"),
]:
    r = subprocess.run(
        ["lark-cli", "docs", "+update", "--doc", URL, "--command", "str_replace",
         "--pattern", pattern, "--content", repl, "--as", "user"],
        capture_output=True, text=True, encoding="utf-8", errors="replace")
    print(f"  '{pattern}' -> '{repl}': rc={r.returncode}")
    if r.returncode != 0:
        print("   stdout:", r.stdout[:600])
        print("   stderr:", r.stderr[:600])

print("done")

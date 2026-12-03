# -*- coding: utf-8 -*-
"""Fix 6-function lecture: add missing #include <format> to 6 code blocks,
and correct binary-search sample outputs (index of 34 is 2, not 8)."""
import json
import io
import re
import subprocess

URL = "https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc"

with io.open(r"D:\Courses\cpp\cpp-coding-2026-0\ai\_fx.xml", "r", encoding="utf-8") as f:
    data = json.load(f)
content = data["data"]["document"]["content"]

# --- Part A: add #include <format> to 6 code blocks via block_replace ---
# block_id -> replacement of the include region (exact XML-escaped match)
include_fixes = {
    "doxcnTzHdZHrQkr7BTxSvDC3HWe": (  # swap-values-wrong.cpp
        "#include &lt;iostream&gt;",
        "#include &lt;format&gt;<br/>#include &lt;iostream&gt;"),
    "doxcnrMZeMif91LG0WVFKcnBwnC": (  # swap-values-ref-function.cpp
        "#include &lt;iostream&gt;",
        "#include &lt;format&gt;<br/>#include &lt;iostream&gt;"),
    "doxcniU8vt3PvQoxg4XxVQo9cbg": (  # binary-search-c-array-function.cpp
        "#include &lt;iostream&gt;",
        "#include &lt;format&gt;<br/>#include &lt;iostream&gt;"),
    "doxcnWHGUMBWAhPYdrqKRc5Pu8g": (  # binary-search-array-function.cpp
        "#include &lt;array&gt;<br/>#include &lt;iostream&gt;",
        "#include &lt;array&gt;<br/>#include &lt;format&gt;<br/>#include &lt;iostream&gt;"),
    "doxcnEjsE1EHDgAFX1uypbzJMIb": (  # binary-search-vector-function.cpp
        "#include &lt;iostream&gt;<br/>#include &lt;vector&gt;",
        "#include &lt;format&gt;<br/>#include &lt;iostream&gt;<br/>#include &lt;vector&gt;"),
    "doxcnDYEnyfQRnrNjffHReZw7cc": (  # binary-search-span-function.cpp
        "#include &lt;array&gt;<br/>#include &lt;iostream&gt;",
        "#include &lt;array&gt;<br/>#include &lt;format&gt;<br/>#include &lt;iostream&gt;"),
}

pre_pattern = re.compile(r'<pre id="(%s)"[^>]*>.*?</pre>' % "|".join(include_fixes), re.DOTALL)


def build_pre(full_pre, block_id):
    """Return the <pre> XML with id removed and include fixed."""
    m = re.match(r'<pre id="[^"]+"([^>]*)>(.*)</pre>', full_pre, re.DOTALL)
    attrs, body = m.group(1), m.group(2)
    old, new = include_fixes[block_id]
    if old not in body:
        raise RuntimeError(f"pattern not found in block {block_id}: {old}")
    body = body.replace(old, new, 1)
    return f"<pre{attrs}>{body}</pre>"


# verify all 6 blocks exist
def find_pre(bid):
    pat = re.compile(r'<pre id="%s"[^>]*>.*?</pre>' % bid, re.DOTALL)
    m = pat.search(content)
    if not m:
        raise RuntimeError(f"block not found: {bid}")
    return m.group(0)

# --- Part B: str_replace for sample outputs ---
str_fixes = [
    ("The index of 34 is 8", "The index of 34 is 2"),
    ("c_array: 8", "c_array: 2"),
    ("std_array: 8", "std_array: 2"),
    ("std_vector: 8", "std_vector: 2"),
]

import sys
mode = sys.argv[1] if len(sys.argv) > 1 else "all"

if mode in ("all", "blocks"):
    print("=== Part A: block_replace for include fixes ===")
    for bid in include_fixes:
        full_pre = find_pre(bid)
        new_pre = build_pre(full_pre, bid)
        r = subprocess.run(
            ["lark-cli", "docs", "+update", "--doc", URL, "--command", "block_replace",
             "--block-id", bid, "--content", new_pre, "--as", "user"],
            capture_output=True, text=True, encoding="utf-8", errors="replace")
        ok = r.returncode == 0
        print(f"  block {bid}: {'OK' if ok else 'FAIL'} rc={r.returncode}")
        if not ok:
            print("   stdout:", r.stdout[:800])
            print("   stderr:", r.stderr[:800])
        else:
            # print compact result
            try:
                j = json.loads(r.stdout)
                print("   result:", j.get("result"), "updated:", j.get("updated_blocks_count"))
            except Exception:
                print("   stdout:", r.stdout[:300])

if mode in ("all", "text"):
    print("=== Part B: str_replace for sample outputs ===")
    for pattern, repl in str_fixes:
        r = subprocess.run(
            ["lark-cli", "docs", "+update", "--doc", URL, "--command", "str_replace",
             "--pattern", pattern, "--content", repl, "--as", "user"],
            capture_output=True, text=True, encoding="utf-8", errors="replace")
        ok = r.returncode == 0
        print(f"  '{pattern}' -> '{repl}': {'OK' if ok else 'FAIL'} rc={r.returncode}")
        if not ok:
            print("   stdout:", r.stdout[:800])
            print("   stderr:", r.stderr[:800])
        else:
            try:
                j = json.loads(r.stdout)
                print("   result:", j.get("result"), "updated:", j.get("updated_blocks_count"))
            except Exception:
                print("   stdout:", r.stdout[:300])

print("done")

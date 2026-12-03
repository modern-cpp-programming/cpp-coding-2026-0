# -*- coding: utf-8 -*-
import subprocess

URL = "https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc"
ANCHOR = "doxcneeUn7DnN46A3V6bhFSYKxg"  # last revision li

content = (
    "<li>2026-11-02：修复源码可编译性问题与样例输出错误：为 6 个代码块"
    "（swap-values-wrong、swap-values-ref、binary-search-c-array、binary-search-array、"
    "binary-search-vector、binary-search-span）补充缺失的 <code>#include &lt;format&gt;</code>"
    "（使用 <code>std::format</code> 却未包含头文件）；修正 4 个二分查找样例输出中 "
    "<code>34</code> 的下标（8 → 2，数组 {12, 23, 34, …} 中 34 位于下标 2）。"
    "以上代码均按 C++20 重新编译运行验证。</li>"
)

r = subprocess.run(
    ["lark-cli", "docs", "+update", "--doc", URL, "--command", "block_insert_after",
     "--block-id", ANCHOR, "--content", content, "--as", "user"],
    capture_output=True, text=True, encoding="utf-8", errors="replace")
print("rc:", r.returncode)
if r.returncode != 0:
    print("stdout:", r.stdout[:1000])
    print("stderr:", r.stderr[:1000])
else:
    print("stdout:", r.stdout[:600])

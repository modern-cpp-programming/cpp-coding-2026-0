# -*- coding: utf-8 -*-
"""Compile all 6-function programs and verify outputs against lecture expected outputs."""
import io
import os
import subprocess
import sys

DIR = r"D:\Courses\cpp\cpp-coding-2026-0\6-function"
os.chdir(DIR)

# name -> (stdin or None, expected stdout)
cases = {
    "is-leap-year-function.cpp": ("2024\n", "2024 is a leap year\n"),
    "leap-declaration.cpp": ("2000\n", "2000 is a leap year\n"),
    "is-prime-function.cpp": ("30\n", "2 3 5 7 11 13 17 19 23 29 \ncount = 10\n"),
    "print-pyramid-function.cpp": ("5\n",
        "    *\n   ***\n  *****\n *******\n*********\n"),
    "print-pyramid-overload-function.cpp": ("3\n",
        "  *\n ***\n*****\n  #\n ###\n#####\n"),
    "selection-sort-min-index-function.cpp": (None, "13 29 36 51 52 66 72 87 98 \n"),
    "swap-values-wrong.cpp": (None, "x = 5, y = 10\n"),
    "swap-values-ref-function.cpp": (None, "x = 10, y = 5\n"),
    "selection-sort-functions.cpp": (None, "13 29 36 51 52 66 72 87 98 \n"),
    "is-palindrome-value-function.cpp": ("abcba\n", "abcba is a palindrome\n"),
    "benchmark-pass-by-value.cpp": (None, None),  # timing output, values vary by machine
    "is-palindrome-ref-function.cpp": ("abc\n", "abc is not a palindrome\n"),
    "binary-search-c-array-function.cpp": (None, "The index of 34 is 8\nThe index of 0 is -1\n"),
    "binary-search-array-function.cpp": (None, "The index of 34 is 8\n"),
    "binary-search-vector-function.cpp": (None, "The index of 34 is 8\n"),
    "binary-search-span-function.cpp": (None, "c_array: 8\nstd_array: 8\nstd_vector: 8\n"),
    "selection-sort-span-function.cpp": (None, "13 29 36 51 52 66 72 87 98 \n"),
}

ok, fail = 0, 0
for name in sorted(cases):
    exe = name[:-4] + ".exe"
    c = subprocess.run(["g++", "-std=c++20", "-Wall", "-Wextra", "-o", exe, name],
                       capture_output=True, text=True, encoding="utf-8", errors="replace")
    status = "COMPILE-OK" if c.returncode == 0 else "COMPILE-FAIL"
    print(f"== {name}: {status}")
    if c.returncode != 0:
        print("   stderr:", c.stderr[:800])
        fail += 1
        continue
    if c.stderr.strip():
        print("   warnings:", c.stderr.strip()[:500])
    stdin_data, expected = cases[name]
    r = subprocess.run([os.path.abspath(exe)], input=stdin_data if stdin_data is not None else "",
                       capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=60)
    actual = r.stdout
    if expected is None:
        print("   [benchmark] output:")
        for line in actual.splitlines():
            print("     |", line)
        ok += 1
        continue
    if actual == expected:
        print("   OUTPUT: MATCH")
        ok += 1
    else:
        print("   OUTPUT: MISMATCH")
        print("   expected:", repr(expected))
        print("   actual  :", repr(actual))
        fail += 1

print(f"\n=== {ok} OK, {fail} FAIL ===")
sys.exit(1 if fail else 0)

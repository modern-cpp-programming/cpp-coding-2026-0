# 4-for

第 4 讲：`for` 循环语句（init-clause / cond-expression / iteration-expression）；用 `for` 遍历数组、双重循环打印星形金字塔、试除法枚举素数、选择排序。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `min-array-while.cpp` | 用 `while` 循环迭代求一组整数的最小值，循环三要素分散在三处 | [min-array-while](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcn8UnVVjc7txiNr7qRF3sklc) |
| 2 | `min-array-for.cpp` | 同一求最小值问题的 `for` 版本，把初始化、条件、增量聚拢到一处 | [min-array-for](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcnsl40qDZ0sLSjlew0sdIzmc) |
| 3 | `min-array-input-known-size.cpp` | 元素个数已知时，用 `std::cin` 配合 `for` 循环读入数组再求最小值 | [min-array-input-known-size](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcnu839ELKA44o5LQjUZyrT0C) |
| 4 | `min-array-input-unknown-size.cpp` | 数组大小也由用户输入：先读 `size`，用足够大的数组与 `for` 循环求最小值 | [min-array-input-unknown-size](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcnuboP5w3FQfKjXDH84FFqDe) |
| 5 | `palindrome-for.cpp` | `for` 双下标对称遍历判断回文：init-clause 同时声明 `left`/`right`，逗号表达式更新 | [palindrome-for](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcn5bNYtgOSQOml6QTvRWVKTd) |
| 6 | `stars.cpp` | 双重嵌套 `for` 打印星形金字塔：先打印空格再打印星号 | [stars](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcnfnnFGB3loJSvJ1TVqdJ0tg) |
| 7 | `primes-bf.cpp` | 试除法暴力枚举 `2..n` 的素数：内层试遍 `[2, i)`，发现因子不退出 | [primes-bf](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcnEhlmqEfWEvscr0t3PRSOQc) |
| 8 | `primes-break.cpp` | 试除法改进：发现因子即 `break` 退出内层循环 | [primes-break](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcnLK23lv5lECMQsdjN382qFh) |
| 9 | `primes-sqrt.cpp` | 试除范围缩小到 `sqrt(i)`（`j * j <= i`），存在有符号整数溢出 UB | [primes-sqrt](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcnDHbcx19pxGRtoPchZdJ1Ib) |
| 10 | `primes.cpp` | 最终版：用 `j <= i / j` 避免溢出，输出 `2..n` 之间所有素数 | [primes](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcnoVwssvqPOCdcnPYlAETroh) |
| 11 | `selection-sort.cpp` | 选择排序：每轮在未排序段选最小值下标并交换，双重 `for` 嵌套 | [selection-sort](https://njusecourse.feishu.cn/wiki/DTdywp9J9iFdlGkALZGc8oHOn8g#doxcn3UYDfU1LoLuQWqYVjpmyBe) |

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`-std=c++20` 源码），并合并为 `pdf/4-for.pdf`。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/min-array-while.pdf` | `pdf/4-for.pdf` |
| 2 | `pdf/min-array-for.pdf` | `pdf/4-for.pdf` |
| 3 | `pdf/min-array-input-known-size.pdf` | `pdf/4-for.pdf` |
| 4 | `pdf/min-array-input-unknown-size.pdf` | `pdf/4-for.pdf` |
| 5 | `pdf/palindrome-for.pdf` | `pdf/4-for.pdf` |
| 6 | `pdf/stars.pdf` | `pdf/4-for.pdf` |
| 7 | `pdf/primes-bf.pdf` | `pdf/4-for.pdf` |
| 8 | `pdf/primes-break.pdf` | `pdf/4-for.pdf` |
| 9 | `pdf/primes-sqrt.pdf` | `pdf/4-for.pdf` |
| 10 | `pdf/primes.pdf` | `pdf/4-for.pdf` |
| 11 | `pdf/selection-sort.pdf` | `pdf/4-for.pdf` |

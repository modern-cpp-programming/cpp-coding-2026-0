# 6-function

第 6 讲：函数（function）——把具有明确意义的计算命名、封装为可复用的操作，区分接口（interface）与实现（implementation）。核心概念：函数定义/声明/调用、形参由实参初始化（[expr.call]）、Pass by Value / Pass by Reference / Pass by Const Reference、`std::span` 非拥有视图、for-each、函数重载、函数组合。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `is-leap-year-function.cpp` | 把闰年判断逻辑封装为 `is_leap_year` 函数，演示返回值与 Pass by Value | [is-leap-year-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcn2gtz2PVET72rr4BbSwfcWb) |
| 2 | `leap-declaration.cpp` | 声明与定义分离：先声明后定义，使 `main()` 能调用定义在其后的函数 | [leap-declaration](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnSaAUh7qdvUnsZ4TWNzXNGb) |
| 3 | `is-prime-function.cpp` | 把素数判断提取为 `is_prime` 函数，Early Return 与函数复用、组合 | [is-prime-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnAcfYbTNYBRQykJ4er7ENpf) |
| 4 | `print-pyramid-function.cpp` | 功能分解：`print_chars` + `print_pyramid` 打印星号金字塔，引入 `void` 与副作用 | [print-pyramid-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnDK3W7C3Yw7LD3ksECLKKag) |
| 5 | `print-pyramid-overload-function.cpp` | 函数重载：单参数版委托双参数版，`print_pyramid(5)` 默认打印星号 | [print-pyramid-overload-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcn6EABxDLM7913otO0ZUMCmg) |
| 6 | `selection-sort-min-index-function.cpp` | 封装"返回最小值下标"为 `index_of_min` 函数（按值传 `std::array`） | [selection-sort-min-index-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnoYyL7h3WF4vHiDhV54wpMe) |
| 7 | `swap-values-wrong.cpp` | 错误示范：按值传参交换不修改调用者变量（Pass by Value 语义） | [swap-values-wrong](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnTzHdZHrQkr7BTxSvDC3HWe) |
| 8 | `swap-values-ref-function.cpp` | 引入引用 `int&`：正确的 swap，形参绑定实参对象并原地修改 | [swap-values-ref-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnrMZeMif91LG0WVFKcnBwnC) |
| 9 | `selection-sort-functions.cpp` | 组合 `index_of_min` 与 `swap_values` 完成选择排序，输出用 for-each | [selection-sort-functions](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcniXKollnTqATYVJzLaW3s4h) |
| 10 | `is-palindrome-value-function.cpp` | 回文判断按值传递：每次调用拷贝整个字符串（复制代价） | [is-palindrome-value-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcne3BWDMO6glnBkUFjFkVGFg) |
| 11 | `benchmark-pass-by-value.cpp` | 实测 50 万字符字符串按值 vs `const` 引用传递耗时（约 1300 倍） | [benchmark-pass-by-value](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnHPBrVadT31EoQOzc8reP7b) |
| 12 | `is-palindrome-ref-function.cpp` | 回文判断 `const std::string&`：只读引用、不拷贝、`const` 承诺 | [is-palindrome-ref-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnXN0q01YTNrMztBxVHyBAQb) |
| 13 | `binary-search-c-array-function.cpp` | 二分查找 V1：C 数组退化为指针，长度作额外参数（易错） | [binary-search-c-array-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcniU8vt3PvQoxg4XxVQo9cbg) |
| 14 | `binary-search-array-function.cpp` | 二分查找 V2：`const std::array<int, 9>&` 固定长度，长度写死在类型中 | [binary-search-array-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnWHGUMBWAhPYdrqKRc5Pu8g) |
| 15 | `binary-search-vector-function.cpp` | 二分查找 V3：`const std::vector<int>&` 动态长度，只服务一种容器 | [binary-search-vector-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnEjsE1EHDgAFX1uypbzJMIb) |
| 16 | `binary-search-span-function.cpp` | 二分查找 V4：`std::span<const int>` 非拥有视图，统一接受三种序列 | [binary-search-span-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnDYEnyfQRnrNjffHReZw7cc) |
| 17 | `selection-sort-span-function.cpp` | 选择排序 `std::span<int>`：通用可修改序列接口，配合 `std::swap` | [selection-sort-span-function](https://njusecourse.feishu.cn/wiki/YHaJwjTNdiG5ikkyZPbc7yS6njc#doxcnquX7dBC34fx79DfdXtpBpc) |

## 被函数机制改写的原始程序

本讲七个案例全部来自前五讲已有的程序，以下原始程序（改写前版本）从 `cpp-coding-2026-0` 其余子目录复制至此，与函数版本对照：

| 案例 | 原始程序 | 函数版本 |
|------|----------|----------|
| `leap` | `leap.cpp`（来自 2-if） | `is-leap-year-function.cpp` / `leap-declaration.cpp` |
| `prime` | `primes.cpp`（来自 4-for） | `is-prime-function.cpp` |
| `stars` | `stars.cpp`（来自 4-for） | `print-pyramid-function.cpp` / `print-pyramid-overload-function.cpp` |
| `selection-sort` | `selection-sort.cpp`（来自 4-for） | `selection-sort-min-index-function.cpp` / `selection-sort-functions.cpp` / `selection-sort-span-function.cpp` |
| `palindrome` | `palindrome-for.cpp`（来自 4-for） | `is-palindrome-value-function.cpp` / `is-palindrome-ref-function.cpp` |
| `binary-search` | `binary-search.cpp`（来自 3-while） | `binary-search-c-array-function.cpp` / `binary-search-array-function.cpp` / `binary-search-vector-function.cpp` / `binary-search-span-function.cpp` |
| `game-of-life` | `game-of-life.cpp`（来自 5-loop） | 本讲仅给出函数分解（outline），完整函数化代码待第 5 讲定稿后同步 |

## 编译与运行验证

- 编译：`g++ -std=c++20 -Wall -Wextra -o <name>.exe <name>.cpp`（GCC 16.2.0）
- 所有 17 个程序编译通过；其中 6 个程序因讲义代码块本身缺少 `#include <format>` 而补充该头文件（`std::format` 必需），其余代码与讲义逐字一致。
- 样例输入/输出与讲义预期逐字符核对：
  - 13 个程序输出与讲义预期完全一致；
  - `benchmark-pass-by-value.cpp` 的耗时数值随硬件/编译器变化（本机实测约 14000 us vs 10 us，结论"按值远慢于引用"不变）；
  - 4 个二分查找程序（V1–V4）实际输出 `The index of 34 is 2`，讲义预期写为 `8`——数组中 34 位于下标 2，程序输出正确，讲义预期值疑为笔误，未修改代码。

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，C++20 源码），并合并为 `pdf/6-function.pdf`。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/is-leap-year-function.pdf` | `pdf/6-function.pdf` |
| 2 | `pdf/leap-declaration.pdf` | `pdf/6-function.pdf` |
| 3 | `pdf/is-prime-function.pdf` | `pdf/6-function.pdf` |
| 4 | `pdf/print-pyramid-function.pdf` | `pdf/6-function.pdf` |
| 5 | `pdf/print-pyramid-overload-function.pdf` | `pdf/6-function.pdf` |
| 6 | `pdf/selection-sort-min-index-function.pdf` | `pdf/6-function.pdf` |
| 7 | `pdf/swap-values-wrong.pdf` | `pdf/6-function.pdf` |
| 8 | `pdf/swap-values-ref-function.pdf` | `pdf/6-function.pdf` |
| 9 | `pdf/selection-sort-functions.pdf` | `pdf/6-function.pdf` |
| 10 | `pdf/is-palindrome-value-function.pdf` | `pdf/6-function.pdf` |
| 11 | `pdf/benchmark-pass-by-value.pdf` | `pdf/6-function.pdf` |
| 12 | `pdf/is-palindrome-ref-function.pdf` | `pdf/6-function.pdf` |
| 13 | `pdf/binary-search-c-array-function.pdf` | `pdf/6-function.pdf` |
| 14 | `pdf/binary-search-array-function.pdf` | `pdf/6-function.pdf` |
| 15 | `pdf/binary-search-vector-function.pdf` | `pdf/6-function.pdf` |
| 16 | `pdf/binary-search-span-function.pdf` | `pdf/6-function.pdf` |
| 17 | `pdf/selection-sort-span-function.pdf` | `pdf/6-function.pdf` |


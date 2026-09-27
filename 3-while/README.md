# 3-while

第 3 讲：循环结构（`while` / `do-while`）与循环三要素；按需引入 `std::string`、`std::vector`、`std::array` 容器。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `euclid.cpp` | 辗转相除法求最大公约数，演示 `while` 循环与数据驱动条件 | [euclid](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcni83kmD4LFfrzQjMElD4auh) |
| 2 | `euclid-bruteforce.cpp` | 从 `min(a, b)` 向下逐个尝试求最大公约数，首次引入 `break` | [euclid-bruteforce](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnLY61daf4TNcU8LsvWX1Ecb) |
| 3 | `euclid-while-decl-wrong.cpp` | 错误示例：把声明写进 `while` 条件，条件声明每轮重建导致死循环 | [euclid-while-decl-wrong](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnyUiZwwCCZCEvoIyODwl8Jh) |
| 4 | `fib.cpp` | 用 `while` 循环计算第 n 个斐波那契数，首次引入 `std::format` | [fib](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnyefBP2YhTQTn8pLexefYMd) |
| 5 | `digits-while.cpp` | `while` 求非负整数位数，`n = 0` 需在循环外加 `if` 特判 | [digits-while](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcny68wF7m34LXqr9tIJPI8Vf) |
| 6 | `digits-do-while.cpp` | `do-while` 求位数：至少执行一次，免去 `0` 的特判 | [digits-do-while](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnGU1EMZnenjBS8aNUgjjHCh) |
| 7 | `palindrome.cpp` | 用 `std::string` 从两端向中间逐对比较，判断字符串是否为回文 | [palindrome](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnb7gMp1Icms9kMdJfHfBrSc) |
| 8 | `binary-search.cpp` | C 传统数组版本二分查找：`sizeof` 求长度、下标访问（越界为 UB） | [binary-search](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnsiWFnT7xOpMs2Ithma3dIb) |
| 9 | `binary-search-array.cpp` | `std::array` 版本二分查找：`size()` 求长度、`at()` 越界检查 | [binary-search-array](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnR4PeEuzf8Vi78twa9eNXMj) |
| 10 | `binary-search-leftmost.cpp` | 二分查找变体：找到 `key` 后继续向左搜索，返回最左端下标 | [binary-search-leftmost](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnpIXAiKznd82MTctGa58bsf) |
| 11 | `josephus-vector-int.cpp` | 约瑟夫环（k=2）模拟：用 `std::vector<int>` 存存活编号，`erase` 删除 | [josephus-vector-int](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnhedgetqMr2FA7zniKPFnZ2) |
| 12 | `josephus-vector-bool.cpp` | 约瑟夫环（k=2）模拟：用 `std::vector<bool>` 标记存活状态，双指针扫描 | [josephus-vector-bool](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#O6rPds1rpobnt3xwEYxcJkSsnbg) |
| 13 | `josephus-formula.cpp` | 约瑟夫环数学公式解：`std::bit_floor` 求最高次幂，O(1) 得幸存者 | [josephus-formula](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#PwG2ddkHdoBDRQxb6sdctM9dnMG) |

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`-std=c++20` 源码），并合并为 `pdf/3-while.pdf`。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/euclid.pdf` | `pdf/3-while.pdf` |
| 2 | `pdf/euclid-bruteforce.pdf` | `pdf/3-while.pdf` |
| 3 | `pdf/euclid-while-decl-wrong.pdf` | `pdf/3-while.pdf` |
| 4 | `pdf/fib.pdf` | `pdf/3-while.pdf` |
| 5 | `pdf/digits-while.pdf` | `pdf/3-while.pdf` |
| 6 | `pdf/digits-do-while.pdf` | `pdf/3-while.pdf` |
| 7 | `pdf/palindrome.pdf` | `pdf/3-while.pdf` |
| 8 | `pdf/binary-search.pdf` | `pdf/3-while.pdf` |
| 9 | `pdf/binary-search-array.pdf` | `pdf/3-while.pdf` |
| 10 | `pdf/binary-search-leftmost.pdf` | `pdf/3-while.pdf` |
| 11 | `pdf/josephus-vector-int.pdf` | `pdf/3-while.pdf` |
| 12 | `pdf/josephus-vector-bool.pdf` | `pdf/3-while.pdf` |
| 13 | `pdf/josephus-formula.pdf` | `pdf/3-while.pdf` |

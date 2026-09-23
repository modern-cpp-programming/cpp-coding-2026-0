# 3-while

第 3 讲：循环结构（`while` / `do-while`）与循环三要素；按需引入 `std::string`、`std::vector`、`std::array` 容器。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `euclid.cpp` | 辗转相除法求最大公约数，演示 `while` 循环与数据驱动条件 | [euclid](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcn2yyuVdeZLD3yXLPiGHq5Lb) |
| 2 | `euclid-bruteforce.cpp` | 从 `min(a, b)` 向下逐个尝试求最大公约数，首次引入 `break` | [euclid-bruteforce](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcn1D95n4UfFyqM6mcNhdoOjc) |
| 3 | `euclid-while-decl-wrong.cpp` | 错误示例：把声明写进 `while` 条件，条件声明每轮重建导致死循环 | [euclid-while-decl-wrong](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnM4zjAkzOhpCtgzZw30Gnsf) |
| 4 | `fib.cpp` | 用 `while` 循环计算第 n 个斐波那契数，首次引入 `std::format` | [fib](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnyefBP2YhTQTn8pLexefYMd) |
| 5 | `digits-while.cpp` | `while` 求非负整数位数，`n = 0` 需在循环外加 `if` 特判 | [digits-while](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcng8atN5cRpR8eC6YBthnQgT) |
| 6 | `digits-do-while.cpp` | `do-while` 求位数：至少执行一次，免去 `0` 的特判 | [digits-do-while](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnKPkVZ4OiQCzWZHXnS1hjXf) |
| 7 | `palindrome.cpp` | 用 `std::string` 从两端向中间逐对比较，判断字符串是否为回文 | [palindrome](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnYSV4R9Sw955hd0CTCvI70c) |
| 8 | `binary-search.cpp` | 有序数组二分查找，返回 `key` 的下标，`-1` 表示未找到 | [binary-search](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnwdEVq9ifAVHkBQGj4QhZxg) |
| 9 | `binary-search-leftmost.cpp` | 二分查找变体：找到 `key` 后继续向左搜索，返回最左端下标 | [binary-search-leftmost](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnkj9XVZ2NgoWF3fDQDEX5cj) |
| 10 | `josephus.cpp` | 约瑟夫环问题模拟，引入 `std::vector<bool>` 记录圈内状态 | [josephus](https://njusecourse.feishu.cn/wiki/Xt5XwgZCCiPyugkg2kFch9z4nsd#doxcnMHv2CaK5fFOLY6IftHaIHf) |

# 5-loops

第 5 讲：循环结构的综合应用与二维数组；用 `std::vector` 求解约瑟夫环、合并有序数组、插入 / 冒泡排序，用嵌套 `std::array` 表示二维数组实现生命游戏、矩阵鞍点与五子棋。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `josephus-vector-int.cpp` | 约瑟夫环（k=2）模拟：用 `std::vector<int>` 存存活士兵编号，`erase` 删除被杀者 | [josephus-vector-int](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcnDZKOsOiXJb3XblIDf0ZG1c) |
| 2 | `josephus-vector-bool.cpp` | 约瑟夫环模拟：用 `std::vector<bool>` 标记存活状态，双指针扫描跳过死者 | [josephus-vector-bool](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcnYKBmBqMj48KgMswZvqPXod) |
| 3 | `josephus-formula.cpp` | 约瑟夫环数学公式解：`std::bit_floor` 求最高二次幂，O(1) 得幸存者 | [josephus-formula](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcnc6yWOTqD7KHIrIMzJylORc) |
| 4 | `game-of-life.cpp` | 康威生命游戏：嵌套 `std::array` 表示含边界圈的二维棋盘，双重循环演化并动画清屏 | [game-of-life](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcnyhCLfYDr5VEz8l0OqyCH1e) |
| 5 | `merge.cpp` | 合并两个有序数组：双下标 `while` 主循环加两个收尾循环 | [merge](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcnJcmbVlgBquy6pe5Ptg9HRd) |
| 6 | `insertion-sort.cpp` | 插入排序：空位写法（`std::size_t j`），随机数组升序排列 | [insertion-sort](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcn2eQahq1H4ynasbbfWNHtdb) |
| 7 | `binary-insertion-sort.cpp` | 二分插入排序：二分查找定位最右端插入位置，再右移元素 | [binary-insertion-sort](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcnAFtZnhSlAIFIg38czAk6rc) |
| 8 | `bubble-sort.cpp` | 冒泡排序：读入整数序列直到 EOF，双重循环相邻交换 | [bubble-sort](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcnHuaEEa7mKWDGqMKumgNbsf) |
| 9 | `bubble-sort-optimized.cpp` | 冒泡排序优化：`has_swap` 标记，某轮无交换即提前 `break` | [bubble-sort-optimized](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcnAaLk8vqMfhXoRsKLkv32tg) |
| 10 | `matrix-saddle.cpp` | 矩阵鞍点：分别标记行最大与列最小，同时满足者用方括号输出 | [matrix-saddle](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcn4YeKCaFxX9lLA0KUFKuOAh) |
| 11 | `gobang.cpp` | 五子棋：`do-while` 主循环，打印棋盘、四方向五连判胜、交互落子 | [gobang](https://njusecourse.feishu.cn/wiki/EbV2wu0VLidff8kwPw9cWLk7n5b#doxcn8maSlXgyorxB2FLrUv1elb) |

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`-std=c++20` 源码），并合并为 `pdf/5-loops.pdf`。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/josephus-vector-int.pdf` | `pdf/5-loops.pdf` |
| 2 | `pdf/josephus-vector-bool.pdf` | `pdf/5-loops.pdf` |
| 3 | `pdf/josephus-formula.pdf` | `pdf/5-loops.pdf` |
| 4 | `pdf/game-of-life.pdf` | `pdf/5-loops.pdf` |
| 5 | `pdf/merge.pdf` | `pdf/5-loops.pdf` |
| 6 | `pdf/insertion-sort.pdf` | `pdf/5-loops.pdf` |
| 7 | `pdf/binary-insertion-sort.pdf` | `pdf/5-loops.pdf` |
| 8 | `pdf/bubble-sort.pdf` | `pdf/5-loops.pdf` |
| 9 | `pdf/bubble-sort-optimized.pdf` | `pdf/5-loops.pdf` |
| 10 | `pdf/matrix-saddle.pdf` | `pdf/5-loops.pdf` |
| 11 | `pdf/gobang.pdf` | `pdf/5-loops.pdf` |

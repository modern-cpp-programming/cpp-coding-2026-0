# 7-udt

第 7 讲：用户定义类型（user-defined type, UDT）。以 `game-of-life` 为案例连续三次重构：`enum class Cell` 限制状态、`struct Position` 组合位置、`class Board` 封装表示与不变式；理解 concrete type、invariant、encapsulation 与 object-based programming。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `game-of-life-cell.cpp` | V1：`enum class Cell` 表示细胞生死状态，棋盘元素由 `int` 改为 `Cell` | [game-of-life-cell](https://njusecourse.feishu.cn/wiki/BiqKwD7DNiHD4zkLlpScluplnjg#doxcnsvj9e4RBMfwvaUB5vVl9iM) |
| 2 | `game-of-life-position.cpp` | V2：`struct Position` 把 `row`/`col` 组合为位置对象，`constexpr std::array<Position, 8>` 初始化图案 | [game-of-life-position](https://njusecourse.feishu.cn/wiki/BiqKwD7DNiHD4zkLlpScluplnjg#doxcnKllEKv7hLtrJJlmlFr73gp) |
| 3 | `game-of-life-board.cpp` | V3：`class Board` 封装 (size+2)×(size+2) 存储与不变式，public interface 与 private implementation 分离 | [game-of-life-board](https://njusecourse.feishu.cn/wiki/BiqKwD7DNiHD4zkLlpScluplnjg#doxcnfvucO2T8IHqa2jUZsFihNb) |

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`-std=c++20` 源码），并合并为 `pdf/7-udt.pdf`。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/game-of-life-cell.pdf` | `pdf/7-udt.pdf` |
| 2 | `pdf/game-of-life-position.pdf` | `pdf/7-udt.pdf` |
| 3 | `pdf/game-of-life-board.pdf` | `pdf/7-udt.pdf` |

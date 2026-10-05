# cpp-coding-2026-0

现代 C++ 程序设计课程代码仓库（2026 学年）。本仓库使用 **C++20** 标准，在 VSCode 环境下开发。

## 目录结构

```
cpp-coding-2026-0/
├── .vscode/              # VSCode 项目配置
├── 0-intro/              # 第 0 讲：入门简介
│   ├── hello.cpp         # 第一个 C++ 程序
│   ├── guess-number-qt/  # Qt 猜数字游戏
│   └── pdf/              # 各源文件导出的 PDF（含合并版）
├── 1-types-io/           # 第 1 讲：变量、类型与输入输出
│   └── pdf/              # 各源文件导出的 PDF（含合并版）
├── 2-if/                 # 第 2 讲：分支与逻辑表达式
│   └── pdf/              # 各源文件导出的 PDF（含合并版）
├── 3-while/              # 第 3 讲：循环与容器入门
│   └── pdf/              # 各源文件导出的 PDF（含合并版）
├── 4-for/                # 第 4 讲：for 循环语句
│   └── pdf/              # 各源文件导出的 PDF（含合并版）
├── 7-udt/                # 第 7 讲：用户定义类型
│   └── pdf/              # 各源文件导出的 PDF（含合并版）
├── .gitignore
└── README.md
```

## 环境要求

- 编译器：GCC 13+（支持 C++20），推荐 GCC 16
- 编辑器：VSCode（推荐安装 C/C++ 扩展）

## 编译与运行

当前各讲的源文件均为独立单文件，直接使用 `g++` 编译即可：

```bash
g++ -std=c++20 -Wall -Wextra -o hello hello.cpp
./hello
```

> **计划**：CMake 构建配置将在 `2-if-for-array` 章节中引入，届时将通过顶层 `CMakeLists.txt` 以 `add_subdirectory` 方式统一管理各讲的多文件构建。

## 课程内容

| 章节 | 目录 | 主题 |
|------|------|------|
| 0 | `0-intro/` | 环境搭建、第一个程序、Qt 入门 |
| 1 | `1-types-io/` | 变量与类型、`std::cout` / `std::format`、`std::cin`、未定义行为（UB） |
| 2 | `2-if/` | 分支结构（`if`/`else`、`switch`/`case`）与逻辑表达式 |
| 3 | `3-while/` | 循环结构（`while` / `do-while`）与容器入门（`std::string`、`std::vector`、`std::array`） |
| 4 | `4-for/` | `for` 循环语句、数组遍历、素数枚举、选择排序 |
| 7 | `7-udt/` | 用户定义类型（`enum class`、`struct`、`class`）、invariant 与封装 |

## 各讲源文件顺序与 PDF 导出

每讲的 `.cpp` 源文件按讲义中的出现顺序排列，并逐个导出为 PDF（含语法高亮），同时按相同顺序合并为一个 PDF，保存在各讲目录的 `pdf/` 子目录中。

### 0-intro

| 顺序 | 源文件 | 单独 PDF |
|------|--------|----------|
| 1 | `hello.cpp` | `pdf/hello.pdf` |

合并版：`pdf/0-intro.pdf`

### 1-types-io

| 顺序 | 源文件 | 单独 PDF |
|------|--------|----------|
| 1 | `circle.cpp` | `pdf/circle.pdf` |
| 2 | `sphere.cpp` | `pdf/sphere.pdf` |
| 3 | `circle-format.cpp` | `pdf/circle-format.pdf` |
| 4 | `sphere-format.cpp` | `pdf/sphere-format.pdf` |
| 5 | `format-error.cpp` | `pdf/format-error.pdf` |
| 6 | `admin.cpp` | `pdf/admin.pdf` |
| 7 | `admin-cin.cpp` | `pdf/admin-cin.pdf` |
| 8 | `ub-uninitialized-value.cpp` | `pdf/ub-uninitialized-value.pdf` |

合并版：`pdf/1-types-io.pdf`

### 2-if

| 顺序 | 源文件 | 单独 PDF |
|------|--------|----------|
| 1 | `min-of-two.cpp` | `pdf/min-of-two.pdf` |
| 2 | `min-of-three.cpp` | `pdf/min-of-three.pdf` |
| 3 | `adult-outside.cpp` | `pdf/adult-outside.pdf` |
| 4 | `adult-inside.cpp` | `pdf/adult-inside.pdf` |
| 5 | `adult-if-init.cpp` | `pdf/adult-if-init.pdf` |
| 6 | `leap-if-else.cpp` | `pdf/leap-if-else.pdf` |
| 7 | `leap-else-if.cpp` | `pdf/leap-else-if.pdf` |
| 8 | `leap-elseif.cpp` | `pdf/leap-elseif.pdf` |
| 9 | `leap.cpp` | `pdf/leap.pdf` |
| 10 | `next-day.cpp` | `pdf/next-day.pdf` |
| 11 | `days-of-month-verbose.cpp` | `pdf/days-of-month-verbose.pdf` |
| 12 | `days-of-month-fallthrough.cpp` | `pdf/days-of-month-fallthrough.pdf` |
| 13 | `days-of-month.cpp` | `pdf/days-of-month.pdf` |
| 14 | `temperature-control-outside.cpp` | `pdf/temperature-control-outside.pdf` |
| 15 | `temperature-control.cpp` | `pdf/temperature-control.pdf` |

合并版：`pdf/2-if.pdf`

### 3-while

| 顺序 | 源文件 | 单独 PDF |
|------|--------|----------|
| 1 | `euclid.cpp` | `pdf/euclid.pdf` |
| 2 | `euclid-bruteforce.cpp` | `pdf/euclid-bruteforce.pdf` |
| 3 | `euclid-while-decl-wrong.cpp` | `pdf/euclid-while-decl-wrong.pdf` |
| 4 | `fib.cpp` | `pdf/fib.pdf` |
| 5 | `digits-while.cpp` | `pdf/digits-while.pdf` |
| 6 | `digits-do-while.cpp` | `pdf/digits-do-while.pdf` |
| 7 | `palindrome.cpp` | `pdf/palindrome.pdf` |
| 8 | `binary-search.cpp` | `pdf/binary-search.pdf` |
| 9 | `binary-search-array.cpp` | `pdf/binary-search-array.pdf` |
| 10 | `binary-search-leftmost.cpp` | `pdf/binary-search-leftmost.pdf` |
| 11 | `josephus-vector-int.cpp` | `pdf/josephus-vector-int.pdf` |
| 12 | `josephus-vector-bool.cpp` | `pdf/josephus-vector-bool.pdf` |
| 13 | `josephus-formula.cpp` | `pdf/josephus-formula.pdf` |

合并版：`pdf/3-while.pdf`

### 4-for

| 顺序 | 源文件 | 单独 PDF |
|------|--------|----------|
| 1 | `min-array-while.cpp` | `pdf/min-array-while.pdf` |
| 2 | `min-array-for.cpp` | `pdf/min-array-for.pdf` |
| 3 | `min-array-input-known-size.cpp` | `pdf/min-array-input-known-size.pdf` |
| 4 | `min-array-input-unknown-size.cpp` | `pdf/min-array-input-unknown-size.pdf` |
| 5 | `palindrome-for.cpp` | `pdf/palindrome-for.pdf` |
| 6 | `stars.cpp` | `pdf/stars.pdf` |
| 7 | `primes-bf.cpp` | `pdf/primes-bf.pdf` |
| 8 | `primes-break.cpp` | `pdf/primes-break.pdf` |
| 9 | `primes-sqrt.cpp` | `pdf/primes-sqrt.pdf` |
| 10 | `primes.cpp` | `pdf/primes.pdf` |
| 11 | `selection-sort.cpp` | `pdf/selection-sort.pdf` |

合并版：`pdf/4-for.pdf`

### 7-udt

| 顺序 | 源文件 | 单独 PDF |
|------|--------|----------|
| 1 | `game-of-life-cell.cpp` | `pdf/game-of-life-cell.pdf` |
| 2 | `game-of-life-position.cpp` | `pdf/game-of-life-position.pdf` |
| 3 | `game-of-life-board.cpp` | `pdf/game-of-life-board.pdf` |

合并版：`pdf/7-udt.pdf`

## 编码规范

- 始终使用 C++20 标准编译（`-std=c++20`）
- 变量声明采用统一初始化（uniform initialization）：`int x{42};`
- 始终初始化变量，避免未定义行为
- 优先使用 `std::format` 进行格式化输出
- 编译时开启警告：`-Wall -Wextra -Wpedantic`

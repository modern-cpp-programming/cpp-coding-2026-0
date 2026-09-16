# cpp-coding-2026-0

现代 C++ 程序设计课程代码仓库（2026 学年）。本仓库使用 **C++20** 标准，在 VSCode 环境下开发。

## 目录结构

```
cpp-coding-2026-0/
├── .vscode/              # VSCode 项目配置
├── 0-intro/              # 第 0 讲：入门简介
│   ├── hello.cpp         # 第一个 C++ 程序
│   ├── guess-number-qt/  # Qt 猜数字游戏
│   └── pdf/               # 各源文件导出的 PDF（含合并版）
├── 1-types-io/           # 第 1 讲：变量、类型与输入输出
│   └── pdf/               # 各源文件导出的 PDF（含合并版）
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

## 编码规范

- 始终使用 C++20 标准编译（`-std=c++20`）
- 变量声明采用统一初始化（uniform initialization）：`int x{42};`
- 始终初始化变量，避免未定义行为
- 优先使用 `std::format` 进行格式化输出
- 编译时开启警告：`-Wall -Wextra -Wpedantic`

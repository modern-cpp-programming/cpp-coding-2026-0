# cpp-coding-2026-0

现代 C++ 程序设计课程代码仓库（2026 学年）。本仓库使用 **C++20** 标准，在 VSCode 环境下开发。

## 目录结构

```
cpp-coding-2026-0/
├── .vscode/              # VSCode 项目配置
├── 0-intro/              # 第 0 讲：入门简介
│   ├── hello.cpp         # 第一个 C++ 程序
│   └── guess-number-qt/  # Qt 猜数字游戏
├── 1-types-io/           # 第 1 讲：变量、类型与输入输出
├── .gitignore
└── README.md
```

## 环境要求

- 编译器：GCC 13+（支持 C++20），推荐 GCC 16
- 构建工具：CMake 3.20+（可选，单文件可直接用 g++ 编译）
- 编辑器：VSCode（推荐安装 C/C++、CMake Tools 扩展）

## 编译与运行

### 单文件直接编译

```bash
g++ -std=c++20 -Wall -Wextra -o hello hello.cpp
./hello
```

### 使用 CMake（多文件夹项目）

```bash
# 配置与构建
cmake -B build
cmake --build build

# 运行某个可执行文件
./build/1-types-io/circle
```

## 课程内容

| 章节 | 目录 | 主题 |
|------|------|------|
| 0 | `0-intro/` | 环境搭建、第一个程序、Qt 入门 |
| 1 | `1-types-io/` | 变量与类型、`std::cout` / `std::format`、`std::cin`、未定义行为（UB） |

## 编码规范

- 始终使用 C++20 标准编译（`-std=c++20`）
- 变量声明采用统一初始化（uniform initialization）：`int x{42};`
- 始终初始化变量，避免未定义行为
- 优先使用 `std::format` 进行格式化输出
- 编译时开启警告：`-Wall -Wextra -Wpedantic`

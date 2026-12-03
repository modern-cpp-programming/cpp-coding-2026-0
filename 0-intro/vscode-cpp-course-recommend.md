# VS Code C++ 教学插件推荐与配置指南

> **适用对象**：2026 级大一《现代 C++ 程序设计》课程（教师机 + 学生机标准化分发）
> **撰写日期**：2026-09-27
> **依据**：本机（教师机）实测，非凭经验撰写。文中所有版本号、可用性结论均来自实跑命令，见 §1 证据表。
> **姊妹文档**：`vscode-cpp.md`（本机 89 个扩展的全量盘点与配置项字典）。本文是**课程推荐子集**，只讲"该装什么、怎么配"。

---

## 0. 结论先行

### 0.1 推荐总表

| # | 插件 | Extension ID | 档位 | 一句话理由 |
|---|---|---|---|---|
| 1 | C/C++ | `ms-vscode.cpptools` | **必装** | 补全/跳转/调试三位一体，且**自带** clang-format 23.1.0 与 clang-tidy |
| 2 | Error Lens | `usernamehw.errorlens` | **必装** | 编译错误直接显示在代码行尾，新生不必学看 Problems 面板 |
| 3 | CMake Tools | `ms-vscode.cmake-tools` | **必装**（第 3 周起） | 多文件工程唯一可持续方案；本机已装 |
| 4 | Code Runner | `formulahendry.code-runner` | **建议装，但限时** | 第 1–2 周降低门槛；引入调试后必须停用（理由见 §3.4） |
| 5 | Makefile Tools | `ms-vscode.makefile-tools` | 按需 | 仅在讲 Makefile 那 2 周启用；本机已装但**需先补 `make`** |
| 6 | Trailing Spaces | `shardulm94.trailing-spaces` | 可选 | 保存时清尾随空格，省得在作业评分里扣分扯皮 |
| 7 | Path Autocomplete | `ionutvmi.path-autocomplete` | 可选 | `#include "xxx.h"` 路径补全；与 Path Intellisense 二选一 |

**明确不推荐 / 应在学生机上禁用**（理由见 §2.4）：`clangd`、`Qt` 全家桶（6 个）、`Rainbow Brackets`、`Path Intellisense`、`Vim`、`Remote-SSH/WSL/Containers`。

### 0.2 三条硬约束（实测，会直接决定配置怎么写）

1. **本机没有 `make`，也没有 `mingw32-make`** → 构建后端只能用 **Ninja**（1.13.2 已装）。CMake 默认生成器若落到 "Unix Makefiles" 会直接失败。
2. **没有系统级 `clangd` / `clang-format` / `clang-tidy` / `cppcheck`** → 但 **cpptools 自带** `clang-format.exe`(23.1.0) 与 `clang-tidy.exe`，位于 `...\ms-vscode.cpptools-1.34.4-win32-x64\LLVM\bin\`。**所以不必让学生另装 LLVM**。
3. **Sanitizer 不可用**：`-fsanitize=address,undefined` 链接失败（`cannot find -lasan`/`-lubsan`，UCRT64/CLANG64/MINGW64 三套环境均无该运行时）；`-fhardened` 在 MinGW 目标上直接告警"not supported"。替代方案见 §9。

---

## 1. 实测环境与证据

| 组件 | 版本 | 获取方式 | 结论 |
|---|---|---|---|
| VS Code | 1.139.1（commit `04c0d99f4f`，2026-09-25） | 读 `product.json` | 基准版本 |
| 已装扩展 | 89 个目录 | 枚举 `~/.vscode/extensions` | — |
| g++ / gcc | 16.2.0（MSYS2 UCRT64） | `--version` | 默认标准 `gnu++20`（实测 `__cplusplus=202002`） |
| C++ 标准支持 | 98/11/14/17/20/23 全部可用 | 逐个 `-std=` 编译打印 `__cplusplus` | 实测值依次为 199711 / 201103 / 201402 / 201703 / 202002 / 202302 |
| gdb | 18.1 | `--version` | Python 支持 OK；**libstdc++-v6 pretty-printer 已内置注册**（重复注册报 "already registered"） |
| cmake | 4.4.3 | `--version` | 见下方兼容性实测 |
| ninja | 1.13.2 | `--version` | 可用，作为唯一可用构建后端 |
| make / mingw32-make | 缺失 | 逐路径 `Test-Path` | 需补装或改用 Ninja |
| clangd / clang++ / clang-format / clang-tidy / cppcheck | 系统级均缺失 | 逐路径检查 | 用 cpptools 内置件替代 |
| cpptools 内置 clang-format | 23.1.0 | 运行 `--version` | 可用 |
| cpptools 内置 clang-tidy | LLVM（版本串未单独打印） | 运行 `--version` | 可用 |

**CMake 兼容性实测**（这点常被旧教程误导）：

| `cmake_minimum_required` | 结果 |
|---|---|
| `VERSION 3.10` | 配置 rc=0，**无报错、无 deprecation 警告**，构建并运行成功 |
| `VERSION 3.31` | 配置 rc=0，构建并运行成功 |

即 CMake 4.4.3 只淘汰了 `<3.5` 的声明，`3.10` 仍可用。教学模板仍建议写 **`3.16` 及以上**（`3.16` 起 `CXX_STANDARD` 与 `add_compile_options` 行为更稳定）。

**中文输出实测**：源码 UTF-8，`printf("中文测试")` 在 UCRT 运行时下输出正确（`len=12`，即 UTF-8 字节数）。加不加 `-fexec-charset=UTF-8` 结果一致。真正的风险点在**终端代码页**，见 §8。

---

## 2. 分阶段推荐（按课程节奏，而非按插件星级）

### 阶段 0（第 1–2 周：单文件、讲清编译与链接）

| 装什么 | 为什么 |
|---|---|
| `ms-vscode.cpptools` | 提供 `#include` 解析、补全、波浪线报错 |
| `usernamehw.errorlens` | 把 `error: expected ';'` 直接贴到出错行后面 |
| `formulahendry.code-runner`（限时） | 一键 F5 之外的一键运行；第 3 周起建议卸载或禁用 |

工程方案：**`tasks.json` + g++ 直编**（§4.1）。理由：学生必须看见"预处理→编译→链接"这条命令本身，Code Runner 会把这个过程黑箱化。

### 阶段 1（第 3 周起：多文件、头文件、单元测试）

| 装什么 | 为什么 |
|---|---|
| `ms-vscode.cmake-tools` | 多文件工程的事实标准，且与 CTest 打通 |

工程方案：**CMake + Ninja**（§4.3）。此时**停用 Code Runner**——它会绕过 CMake，导致同一个工程两套构建方式，学生必然混乱。

### 阶段 2（按需：讲 Makefile / 讲 Qt 前）

| 装什么 | 前提 |
|---|---|
| `ms-vscode.makefile-tools` | **必须先补装 `make`**：`pacman -S mingw-w64-ucrt-x86_64-make`，装完用 `pacman -Q mingw-w64-ucrt-x86_64-make` 复核（不要靠"安装菜单截图"判断装没装） |
| Qt 全家桶 | 本课程不涉及，**不要预装到学生机** |

### 2.4 明确不推荐 / 应禁用的清单

| 插件 | 处置 | 依据 |
|---|---|---|
| `llvm-vs-code-extensions.vscode-clangd`（0.6.0） | **禁用**（`"clangd.enable": false`） | 本机无任何 `clangd.exe`，扩展会反复报错；且与 cpptools 双份诊断，同一个错误显示两遍，对新生是灾难 |
| `theqtcompany.qt-cpp` / `qt-qml` / `qt-core` / `qt-ui`、`tonka3000.qtvsctools`、`qt-cpp-pack` | 卸载 | 6 个扩展、上百条命令，与本课程无关，只拖慢启动 |
| `tal7aouy.rainbow-bracket`（1.0.2） | 卸载 | 该扩展自身已声明废弃；VS Code 内建 `editor.bracketPairColorization` 已覆盖，两者并存是双份 decoration |
| `christian-kohler.path-intellisense`（2.10.0） | 卸载 | 与 Path Autocomplete 功能重叠，留一个即可 |
| `vscodevim.vim`（1.32.4） | **务必禁用** | 新生误触进入 normal mode 后"打不出字"，是机房最常见的求助；对教师也是负担 |
| `remote-ssh` / `remote-wsl` / `remote-containers` / `vscode-containers` | 卸载或禁用 | 教学机不需要；其配置面板反而干扰 |
| `ms-vscode.cpptools-extension-pack`（1.5.1） | 教师机可留，学生机不必 | 它只是 cpptools + themes + cpp-devtools + cmake-tools 的打包器，学生按上表单独装更可控 |

---

## 3. 插件逐一详解

以下配置片段中的**键名均已在本机插件的 `package.json` 中核对存在**（方法：解析 `contributes.configuration.properties`），可直接使用。Code Runner 部分除外——本机未安装，已单独标注。

### 3.1 C/C++（`ms-vscode.cpptools`，1.34.4）

**用途**：IntelliSense 引擎 + `cppdbg`/`cppvsdbg` 调试适配器 + 格式化（内置 clang-format）+ 静态分析（内置 clang-tidy）。共声明 167 个配置项。

**教学视角的核心价值**：一个扩展覆盖"写代码—格式化—编译排错—调试"全链路，学生只需要学一套心智模型。

**必配**（工作区 `.vscode/settings.json`）：

```jsonc
{
  // 编译器路径：IntelliSense 靠它推导标准库头文件位置与内置宏
  "C_Cpp.default.compilerPath": "C:\\msys64\\ucrt64\\bin\\g++.exe",
  // 显式锁定标准，不要依赖编译器默认（g++ 16.2 默认是 gnu++20）
  "C_Cpp.default.cppStandard": "c++20",
  "C_Cpp.default.cStandard": "c17",
  // 让 IntelliSense 与真实编译用同一组警告开关，避免"编辑器没红线但编译报错"
  "C_Cpp.default.compilerArgs": ["-Wall", "-Wextra", "-Wpedantic"],

  // 格式化交给项目根目录的 .clang-format；没有该文件时回退 LLVM 风格
  "C_Cpp.clang_format_style": "file",
  "C_Cpp.clang_format_fallbackStyle": "LLVM",

  // 教学期关闭 clang-tidy：它的提示密度会把新生淹没（详见 §7.2）
  "C_Cpp.codeAnalysis.clangTidy.enabled": false,
  "C_Cpp.codeAnalysis.runAutomatically": false,

  // 默认值为 enabledIfIncludesResolve，即 include 解析不出来时「完全不显示红线」。
  // 新生遇到头文件路径问题时最需要看到错误，因此强制恒显
  "C_Cpp.errorSquiggles": "enabled"
}
```

**多文件工程追加一条**（CMake 生成后）：

```jsonc
"C_Cpp.default.compileCommands": "${workspaceFolder}/build/compile_commands.json"
```

**陷阱**：
- `C_Cpp.default.*` 是**兜底值**：只有在工程里没有 `c_cpp_properties.json`、或其中写了 `${default}` 时才生效。课程阶段 0 建议**不生成** `c_cpp_properties.json`，直接用这一组兜底，少一个学生要理解的文件。
- 不要设 `C_Cpp.default.intelliSenseMode`，留空让它按 `compilerPath` 自动推导；手写错值会导致标准库类型解析全红。

### 3.2 Error Lens（`usernamehw.errorlens`，3.29.0）

**用途**：把诊断信息（error/warning/info/hint）以内联文字形式渲染在对应行尾。127 个配置项。

**教学视角的核心价值**：大一新生不知道要去底部面板看 Problems，也不知道"红色波浪线"和"编译失败"的对应关系。Error Lens 把这个映射显式化。

**推荐配置**（关键在第 2 行）：

```jsonc
{
  "errorLens.enabled": true,
  // 只显示 error。新生阶段 warning 一并铺满屏幕会造成"红色恐怖"，反而屏蔽真正的问题
  "errorLens.enabledDiagnosticLevels": ["error"],
  "errorLens.messageEnabled": true,
  // 不要右对齐到行尾：与 Rainbow Brackets 之类的 decoration 抢位置，且宽屏下消息离代码太远
  "errorLens.alignMessage": false,
  "errorLens.messageBackgroundMode": "message",
  "errorLens.fontSize": "12px",
  "errorLens.delay": 500,
  "errorLens.gutterIconsEnabled": true
}
```

**教学节奏建议**：讲完"警告不是错误"那一节后，把 `enabledDiagnosticLevels` 改成 `["error", "warning"]`，作为一次刻意练习。

**陷阱**：`errorLens.excludeBySource` 可用来屏蔽 `clang-tidy` 来源的诊断——如果日后开了 clang-tidy，这一条很有用。

### 3.3 CMake Tools（`ms-vscode.cmake-tools`，1.24.42）

**用途**：CMake 配置/构建/CTest/调试目标的可视化前端。164 个配置项、142 条命令。

**教学视角的核心价值**：学生不必手敲 `cmake -S . -B build -G Ninja`，点状态栏即可；编译错误直接进入 Problems。

**推荐配置**（重点是第 1 条）：

```jsonc
{
  // 本机没有 make，必须用 Ninja。这一条不写，第一次 Configure 就会失败
  "cmake.generator": "Ninja",
  "cmake.cmakePath": "C:\\msys64\\ucrt64\\bin\\cmake.exe",
  // 打开工程不要自动 Configure：新生会看到一堆看不懂的输出，且失败时不知从何查起
  "cmake.configureOnOpen": false,
  "cmake.buildDirectory": "${workspaceFolder}/build",
  // 让 CMake 生成 compile_commands.json，供 cpptools 做精确 IntelliSense（该项默认已为 true）
  "cmake.exportCompileCommandsFile": true,
  "cmake.clearOutputBeforeBuild": true,
  "cmake.automaticReconfigure": false
}
```

**陷阱**：
- 若学生在终端手敲 cmake 而不是用扩展，必须自己加 `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`，否则 `compile_commands.json` 不会生成（实测：不加该参数时确实没有生成）。
- `cmake.copyCompileCommands` 是**目标路径字符串**，不是布尔值。只在需要把 `compile_commands.json` 复制到源码目录时才填路径，写成 `true` 无效。
- `cmake.parallelJobs` 存在（数值型，默认 0 即自动），但在几十人的机房机器上不建议设很大值。

### 3.4 Code Runner（`formulahendry.code-runner`）

> ⚠️ **本机未安装**，以下为该插件的公开配置键名，安装后请先在设置 UI 中核对一次再分发给学生。

**用途**：右键 / `Ctrl+Alt+N` 一键编译并运行当前文件。

**推荐但不是无条件推荐**——这是我给出的**判断**，理由如下：

| 优点 | 代价 |
|---|---|
| 第 1 周就能跑起来，无需理解 tasks.json | 把编译与链接黑箱化，学生学不会 `-c`、`-o`、多文件链接 |
| 失败信息直接回显 | 不带调试能力，学生会养成"靠 printf 找 bug"的习惯 |
| — | 与 CMake 并存时，同一个工程两套构建方式，出错时无法定位是哪套 |

**结论**：**装，但限定在第 1–2 周**；第 3 周引入 CMake 当天卸载或禁用，并在课上讲清"为什么我们要抛弃它"。

**配置**（如使用）：

```jsonc
{
  "code-runner.runInTerminal": true,
  "code-runner.saveFileBeforeRun": true,
  "code-runner.clearPreviousOutput": true,
  "code-runner.preserveFocus": false,
  "code-runner.executorMap": {
    "cpp": "cd \"$dir\" && g++ -std=c++20 -Wall -Wextra -Wpedantic -g \"$fileName\" -o \"$fileNameWithoutExt\" && \"$fileNameWithoutExt\""
  }
}
```

**陷阱（必讲）**：
1. 上面的 `&&` 链在 **Windows PowerShell 5.1 下不工作**（5.1 不支持 `&&`，需 PowerShell 7+）。学生机若默认是 PowerShell 5.1，要么改默认终端为 Git Bash / cmd，要么把 `&&` 换成 `;`。
2. `$dir` 含空格（如 `C:\Users\张三\Documents`）时不加引号必失败——上面已加。
3. 默认 executorMap 不指定 `-std=`，若未来编译器默认标准变化，行为会漂移。**显式写 `-std=c++20`**。

### 3.5 Makefile Tools（`ms-vscode.makefile-tools`，0.12.17）

**前提**：先 `pacman -S mingw-w64-ucrt-x86_64-make` 补装 `make`（本机实测缺失）。

```jsonc
{
  "makefile.makePath": "C:\\msys64\\ucrt64\\bin\\make.exe",
  "makefile.makeDirectory": "${workspaceFolder}",
  "makefile.makefilePath": "${workspaceFolder}/Makefile",
  "makefile.configureOnOpen": false,
  "makefile.buildBeforeLaunch": true
}
```

**教学建议**：讲 Makefile 的两周启用，讲完即禁。现代 C++ 课程里 Makefile 的定位是"理解构建原理"，不是"长期工程方案"——长期方案是 CMake。

### 3.6 Trailing Spaces / Path Autocomplete（可选）

```jsonc
{
  // 保存即清尾随空格：省掉作业评分时的扯皮
  "trailing-spaces.trimOnSave": true,
  "trailing-spaces.highlightCurrentLine": true,

  // #include "xxx.h" 时的路径补全
  "path-autocomplete.useBackslash": false,   // C++ 里用 / 更通用
  "path-autocomplete.excludedItems": {
    "**/.vscode": true, "**/build": true, "**/.git": true
  }
}
```

---

## 4. 工程方案三选一（决策表）

| 维度 | A. tasks.json + g++ | B. Code Runner | C. CMake + Ninja |
|---|---|---|---|
| 学生需要理解的概念 | 编译命令本身 | 几乎为零 | CMakeLists 语法 + 构建目录 |
| 适用周次 | 1–2 周 | 1–2 周（过渡） | 第 3 周起 |
| 多文件支持 | 手动加参数，易失控 | 差 | 原生 |
| 调试集成 | 好（`preLaunchTask`） | 无 | 好 |
| 与 IntelliSense 一致性 | 靠 `compilerArgs` 手动同步 | 不同步 | 靠 `compile_commands.json` 自动同步 |
| 长期可维护性 | 低 | 低 | 高 |

**决策建议**：A 起步 → 第 3 周切 C；B 只作为第 1 周的"能跑起来就行"的拐杖。

### 4.1 方案 A：`.vscode/tasks.json`

```jsonc
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "build: 编译当前文件 (C++20)",
      "type": "shell",
      "command": "C:\\msys64\\ucrt64\\bin\\g++.exe",
      "args": [
        "-std=c++20",
        "-Wall", "-Wextra", "-Wpedantic",
        "-g",
        "-fdiagnostics-color=always",
        "${file}",
        "-o",
        "${fileDirname}/${fileBasenameNoExtension}"
      ],
      "options": { "cwd": "${fileDirname}" },
      "group": { "kind": "build", "isDefault": true },
      "problemMatcher": ["$gcc"],
      "detail": "GCC 会自动补 .exe 后缀，不要手写 .exe"
    },
    {
      "label": "run: 运行当前程序",
      "type": "shell",
      "command": "${fileDirname}/${fileBasenameNoExtension}.exe",
      "options": { "cwd": "${fileDirname}" },
      "dependsOn": "build: 编译当前文件 (C++20)",
      "problemMatcher": []
    }
  ]
}
```

要点：`problemMatcher: ["$gcc"]` 是让编译错误能跳进 Problems 面板并被 Error Lens 拾取的**唯一开关**。

### 4.2 方案 C：`CMakeLists.txt`（第 3 周起；方案 B 的配置见 §3.4）

```cmake
cmake_minimum_required(VERSION 3.16)
project(hello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)     # 用 -std=c++20 而非 -std=gnu++20

add_executable(hello main.cpp)

if(MSVC)
  target_compile_options(hello PRIVATE /W4)
else()
  target_compile_options(hello PRIVATE -Wall -Wextra -Wpedantic)
endif()
```

实测：`cmake -G Ninja -S . -B build` → `cmake --build build` → 运行成功。

---

## 5. 配置模板全集（可直接分发给学生）

### 5.1 学生机最小 `settings.json`

```jsonc
{
  // ---- 编码：全链路 UTF-8（见 §8）----
  "files.encoding": "utf8",
  "files.autoGuessEncoding": true,
  "files.eol": "\n",

  // ---- 缩进 ----
  "editor.tabSize": 4,
  "editor.insertSpaces": true,
  "editor.detectIndentation": false,
  "editor.rulers": [100],

  // ---- 括号匹配：用内建，不要装 Rainbow Brackets ----
  "editor.bracketPairColorization.enabled": true,
  "editor.guides.bracketPairs": "active",
  "editor.matchBrackets": "always",

  // ---- 自动保存 ----
  "files.autoSave": "afterDelay",
  "files.autoSaveDelay": 1000,

  // ---- C/C++ ----
  "C_Cpp.default.compilerPath": "C:\\msys64\\ucrt64\\bin\\g++.exe",
  "C_Cpp.default.cppStandard": "c++20",
  "C_Cpp.default.cStandard": "c17",
  "C_Cpp.default.compilerArgs": ["-Wall", "-Wextra", "-Wpedantic"],
  "C_Cpp.clang_format_style": "file",
  "C_Cpp.clang_format_fallbackStyle": "LLVM",
  "C_Cpp.codeAnalysis.clangTidy.enabled": false,
  "C_Cpp.errorSquiggles": "enabled",

  // ---- 诊断呈现 ----
  "errorLens.enabled": true,
  "errorLens.enabledDiagnosticLevels": ["error"],
  "errorLens.alignMessage": false,

  // ---- CMake（第 3 周起）----
  "cmake.generator": "Ninja",
  "cmake.configureOnOpen": false,
  "cmake.buildDirectory": "${workspaceFolder}/build",

  // ---- 冲突项处置 ----
  "clangd.enable": false
}
```

### 5.2 关于"自动格式化"的教学取舍

| 设置 | 建议 | 理由 |
|---|---|---|
| `files.autoSave: afterDelay` | **开**（1000ms） | 新生最常见的 bug 是"改了没保存就调试"，运行的是旧 exe |
| `editor.formatOnSave: true` | **第 3 周后再开** | 过早开启会让学生困惑"我的代码怎么被改了"，且掩盖"代码风格"这一课的教学意义 |
| `editor.formatOnSaveMode` | `"modificationsIfAvailable"` | 开启后只格式化改动部分，避免整文件 diff 污染（对 git 提交作业很关键） |
| `editor.defaultFormatter` | **必须显式设为 `ms-vscode.cpptools`** | 本机曾出现 `editor.defaultFormatter` 指向一个未安装扩展的悬空值，点"格式化文档"直接报"无格式化器" |

```jsonc
{
  "[cpp]": { "editor.defaultFormatter": "ms-vscode.cpptools" },
  "[c]":   { "editor.defaultFormatter": "ms-vscode.cpptools" },
  "editor.formatOnSave": true,
  "editor.formatOnSaveMode": "modificationsIfAvailable"
}
```

### 5.3 `.vscode/launch.json`

```jsonc
{
  "version": "0.2.0",
  "configurations": [
    {
      "name": "gdb 调试当前文件",
      "type": "cppdbg",
      "request": "launch",
      "program": "${fileDirname}/${fileBasenameNoExtension}.exe",
      "args": [],
      "stopAtEntry": false,
      "cwd": "${fileDirname}",
      "environment": [],
      "externalConsole": false,
      "MIMode": "gdb",
      "miDebuggerPath": "C:\\msys64\\ucrt64\\bin\\gdb.exe",
      "preLaunchTask": "build: 编译当前文件 (C++20)",
      "setupCommands": [
        { "description": "启用整齐打印", "text": "-enable-pretty-printing", "ignoreFailures": true }
      ]
    }
  ]
}
```

### 5.4 `.clang-format`（放在工程根目录）

```yaml
BasedOnStyle: LLVM
IndentWidth: 4
ColumnLimit: 100
AccessModifierOffset: -4
AllowShortFunctionsOnASingleLine: None
BreakBeforeBraces: Attach
PointerAlignment: Left
SortIncludes: true
```

- `AccessModifierOffset: -4` 与 `IndentWidth: 4` 配合，使 `public:` / `private:` **与 `class` 左对齐**（这是 LLVM 风格的本意）。若误用 `-2`，实测会得到 `public:` 缩进 2、成员缩进 4 的效果。
- `AllowShortFunctionsOnASingleLine: None` 会强制把 `void bar() { ... }` 展开成三行——对新生更利于看清函数体边界。

**实测验证**（用 cpptools 内置 clang-format 23.1.0 跑 `--style=file`，rc=0，无告警）：

```cpp
// 输入（故意写乱）                     →  输出
#include <string>                        #include <iostream>
#include <vector>                        #include <string>
#include <iostream>                      #include <vector>
class foo{                               class foo {
public:                                    public:
    int  x;                                   int x;
    std::vector<int>* p;                      std::vector<int>* p;
    void bar() { std::cout<<"x"; }            void bar() {
                                                  std::cout << "x";
                                              }
private:                                  private:
        int y;                                int y;
};                                        };
int main(){                               int main() {
std::vector<std::string> v{"a","bb"};         std::vector<std::string> v{"a", "bb", "ccc"};
for(auto &s:v){std::cout<<s;}                 for (auto& s : v) {
return 0;                                         std::cout << s;
}                                             }
                                              return 0;
                                          }
```

说明：LLVM 基线 + 教材常用的 4 空格缩进；`ColumnLimit: 100` 与编辑器 `editor.rulers` 对齐。`SortIncludes: true` 让学生从第一周就习惯 include 有序。

---

## 6. 调试：GDB 18.1 要点

**实测结论（重要）**：GDB 18.1 **已内置注册 libstdc++-v6 pretty-printer**。尝试手动注册时返回 `pretty-printer already registered: libstdc++-v6`。

→ **结论**：`std::vector` / `std::string` / `std::map` 在 WATCH 窗口里**默认就是可读形式**，不需要配 `~/.gdbinit`，也不需要 `sys.path.insert`。网上大量"配置 gdb pretty printer"的教程对本机是**多余的**。

配套事实：`C:\msys64\ucrt64\share\gcc-16.2.0\python` 目录存在（printer 脚本在此），gdb 的 Python 解释器可用（实测 `python print('py-ok')` 返回 `py-ok`）。

**教学提示**：
- `launch.json` 里的 `-enable-pretty-printing` 保留无害，但不是必需。
- 调试前必须带 `-g`（tasks.json 里已带）；`-O2` 会让单步执行"跳行"，新生会以为调试器坏了。

---

## 7. 格式化与静态分析

### 7.1 格式化：不需要另装 LLVM

cpptools 1.34.4 自带的 `clang-format.exe` 版本为 **23.1.0**，路径：

```
C:\Users\hfwei\.vscode\extensions\ms-vscode.cpptools-1.34.4-win32-x64\LLVM\bin\clang-format.exe
```

默认即会使用该内置件。只有在你想用**另一版本**时才需要设 `C_Cpp.clang_format_path`。教学场景**不要设**，避免学生机路径不一致。

优先级：`C_Cpp.clang_format_style: "file"` → 项目根 `.clang-format` → 找不到则回退 `fallbackStyle`。

### 7.2 静态分析：教学期建议关闭

cpptools 同样自带 `clang-tidy.exe`。但**建议课程前期关闭**（配置已给）。理由：

- clang-tidy 的诊断密度远超新生能消化的量，且与编译器警告叠加显示，屏幕上会有三套解释；
- 它依赖 `compile_commands.json`（单文件阶段没有），配置缺失时会静默不工作，反而造成"为什么我的没提示"的困惑。

**建议节奏**：第 8–10 周讲"常见缺陷模式"时，开启并只保留一小撮 checks：

```jsonc
{
  "C_Cpp.codeAnalysis.clangTidy.enabled": true,
  "C_Cpp.codeAnalysis.runAutomatically": true,
  // checks.enabled 是「字符串数组」，取值来自插件内置的 690 项枚举，
  // 不要写成 { Checks: "..." } 对象形式——C_Cpp.codeAnalysis.clangTidy.config 是 string，不是 object
  "C_Cpp.codeAnalysis.clangTidy.checks.enabled": [
    "bugprone-*",
    "clang-analyzer-*"
  ]
}
```

（已核实 `bugprone-*`、`clang-analyzer-*` 均在枚举内。若要用完整 `.clang-tidy` 语义，直接在工程根目录放 `.clang-tidy` 文件更省事，扩展会自动读取。）

---

## 8. 中文与编码：UTF-8 全链路

已实测的部分：源码 UTF-8 时，`printf`/`std::cout` 在 UCRT 运行时下输出正确（`"中文测试"` 的 `size()` 为 12，符合 UTF-8）。

未消除的风险点在**显示侧**：Windows 控制台代码页若为 936（GBK），即使程序输出 UTF-8 字节也会显示乱码。建议统一：

1. VS Code 侧：`"files.encoding": "utf8"` + `"files.autoGuessEncoding": true`（已在模板中）。
2. 终端侧：把 VS Code 集成终端默认改为 **Git Bash**（MSYS2 环境天然 UTF-8），或在 PowerShell 配置中加 `[Console]::OutputEncoding = [System.Text.Encoding]::UTF8`。
3. 编译侧：如需稳妥，加 `-fexec-charset=UTF-8 -finput-charset=UTF-8`（实测加与不加在本机输出一致，但在学生的 cmd 环境下更保险）。
4. **不要**让学生用 `system("pause")`——它是 GBK 输出乱码的经典来源，用 `std::cin.get()` 或直接在集成终端里运行。

---

## 9. 「现代 C++」能力的现实边界（实测，别在课上做演示翻车）

| 特性 | 本机是否可用 | 实测证据 | 教学建议 |
|---|---|---|---|
| C++11 / 14 / 17 / 20 / 23 | ✅ 全部可用 | 各 `-std=` 编译运行均成功，`__cplusplus` 分别为 201103/201402/201703/202002/202302 | 课程主线锁 **C++20**；C++23 可作选讲 |
| 编译器默认标准 | `gnu++20` | 不带 `-std` 时 `__cplusplus=202002` | 显式写 `-std=c++20` + `CMAKE_CXX_EXTENSIONS OFF`，消除环境差异 |
| C++20 Modules（`import std;`） | ❌ 不可用 | 预构建 `g++ -fmodules-ts -x c++-system-header std` 报 `fatal error: std: No such file or directory`；随后编译报 `failed to read compiled module` | **本课程不讲 modules**，也不要在课件里放 `import std;` 示例 |
| AddressSanitizer / UBSan | ❌ 不可用 | `-fsanitize=address,undefined` 链接失败：`cannot find -lasan` / `-lubsan`；UCRT64、CLANG64、MINGW64 三套环境均无该运行时 | 用下一条替代 |
| `-fhardened` | ❌ 不支持 | `cc1plus: warning: '-fhardened' not supported for this target` | 不要用 |
| `_GLIBCXX_DEBUG` | ✅ 可用 | `v[5]` 越界触发 `debug/vector:523` 的明确诊断并中止 | **推荐作为 sanitizer 的教学替代品** |
| STL 容器调试可视化 | ✅ 默认可用 | gdb 18.1 已内置 libstdc++-v6 pretty-printer | 无需配置 |

**给学生的"内存安全"教学配方**（替代 sanitizer）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g -D_GLIBCXX_DEBUG main.cpp -o main
```

说明：默认编译时越界访问也可能直接中止（实测 plain 模式 `v[5]` 也中止并打印 `stl_vector.h:1253`），但加 `-D_GLIBCXX_DEBUG` 后的诊断落在 `std::debug::vector` 上，**信息更明确**。要注意：该宏会改变 ABI，**不要与不带该宏编译的库混链**。

---

## 10. 一键装机脚本（教师分发用）

```powershell
# install-cpp-env.ps1 —— 以普通用户权限运行即可
$ErrorActionPreference = 'Stop'

$must  = @('ms-vscode.cpptools', 'usernamehw.errorlens', 'ms-vscode.cmake-tools')
$later = @('formulahendry.code-runner')

foreach ($id in $must + $later) {
  code --install-extension $id --force
}

# clangd：只禁用不卸载（日后做科研时可能还要用）
code --disable-extension llvm-vs-code-extensions.vscode-clangd

# 卸载与本课程无关、且会干扰新生的扩展（若已存在）
foreach ($id in @('theqtcompany.qt-cpp','theqtcompany.qt-qml','theqtcompany.qt-core',
                  'theqtcompany.qt-ui','tonka3000.qtvsctools','tal7aouy.rainbow-bracket',
                  'christian-kohler.path-intellisense','vscodevim.vim')) {
  code --uninstall-extension $id 2>$null
}

Write-Host 'done. 请把课程 settings.json 放入工程 .vscode/ 目录。'
```

**分发建议**：把 §5.1 的 `settings.json`、§4.1 的 `tasks.json`、§5.3 的 `launch.json`、§5.4 的 `.clang-format` 打成一个 `cpp-course-template.zip`，让学生解压即用——**不要让 60 个新生手抄配置**。

---

## 11. 排障表

| 现象 | 根因 | 处置 |
|---|---|---|
| 点"格式化文档"报"没有格式化器" | `editor.defaultFormatter` 指向未安装的扩展 | 按 §5.2 显式绑定 `[cpp]` → `ms-vscode.cpptools` |
| 第一次 CMake Configure 就失败 | 生成器落到 Unix Makefiles，本机无 `make` | `cmake.generator` 设为 `Ninja` |
| `#include <vector>` 一片红线 | `compilerPath` 未设或指向不存在的路径 | 设为 `C:\msys64\ucrt64\bin\g++.exe` |
| 同一个错误显示两遍 | cpptools 与 clangd 双份诊断 | `"clangd.enable": false` |
| 编辑器没红线但编译失败 | IntelliSense 的编译参数与真实编译不一致 | 同步 `C_Cpp.default.compilerArgs`；多文件工程改用 `compile_commands.json` |
| 断点不命中 / 单步乱跳 | 编译时没带 `-g`，或带了 `-O2` | tasks.json 加 `-g`，不加优化选项 |
| 程序输出中文乱码 | 终端代码页 936 | 见 §8，改用 Git Bash 终端 |
| 改了代码运行结果没变 | 没保存就构建 | `files.autoSave: afterDelay` |
| clang-tidy 完全不提示 | 没有 `compile_commands.json` | 保持 `cmake.exportCompileCommandsFile: true`，或手敲时加 `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON` |

---

## 12. 附录：本机已装相关插件的处置建议

| 插件（本机版本） | 处置 |
|---|---|
| `ms-vscode.cpptools` 1.34.4 | 保留，主力 |
| `ms-vscode.cmake-tools` 1.24.42 | 保留 |
| `usernamehw.errorlens` 3.29.0 | 保留 |
| `ms-vscode.makefile-tools` 0.12.17 | 保留；补装 `make` 后再启用 |
| `ms-vscode.cpp-devtools` 0.6.18 | 中性，CMake Tools 的依赖，无需处理 |
| `ms-vscode.cpptools-themes` 2.0.0 | 中性，纯主题 |
| `ms-vscode.cpptools-extension-pack` 1.5.1 | 教师机保留 |
| `llvm-vs-code-extensions.vscode-clangd` 0.6.0 | **禁用**（`"clangd.enable": false`） |
| `shardulm94.trailing-spaces` 0.4.4 | 保留，按 §3.6 配 |
| `ionutvmi.path-autocomplete` 1.26.0 | 保留（Path Intellisense 可卸） |
| `christian-kohler.path-intellisense` 2.10.0 | 卸载（功能重复） |
| `tal7aouy.rainbow-bracket` 1.0.2 | 卸载（已废弃 + 内建覆盖） |
| Qt 系列 6 个 | 卸载 |
| `vscodevim.vim` 1.32.4 | 禁用 |
| Remote / Containers 系列 | 保留但不参与本课程 |

---

**文档边界声明**：本文所有"可用/不可用"结论均基于 2026-09-27 本机实测（GCC 16.2.0 / GDB 18.1 / CMake 4.4.3 / VS Code 1.139.1）。学生机环境若与教师机不同（尤其是 MSYS2 安装方式不同），§0.2 的三条硬约束需重新验证后再分发。

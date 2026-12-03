# VS Code C++ 开发环境：插件与配置全景手册

> 生成时间：2026-09-26
> 数据来源（本机实测，非推断）：
> - 用户级设置：`C:\Users\hfwei\AppData\Roaming\Code\User\settings.json`
> - 插件安装目录：`C:\Users\hfwei\.vscode\extensions`（共 **88** 个已安装扩展）
> - 工作区设置：`D:\Courses\cpp\cpp-coding-2026-0\.vscode\settings.json`、`.vscode\tasks.json`
> - 各项配置项的**含义与默认值**取自每个插件自身的 `package.json`（`contributes.configuration`）与其英文语言包 `package.nls.json`
> - 工具链二进制存在性由文件系统直接检测
>
> 标注约定：`【实测】`= 本次扫描直接读到的事实；`【建议】`= 基于事实给出的推荐；`【注意】`= 存在风险或已失效的配置。

---

## 0. 结论先行

扫描 88 个已安装扩展后，与 C++ 开发直接相关的共 **13 个**，辅助性（诊断呈现、括号配色、路径补全、远程开发）共 **10 个**。三个最需要先处理的问题：

| # | 问题 | 性质 | 处理建议 |
|---|---|---|---|
| 1 | `editor.defaultFormatter` 被设为 `"GitHub.copilot-chat"`，但该扩展**未安装** | 【实测】悬空引用 | C++ 文件的 `Format Document` 会报"未安装格式化器"。应改为 `ms-vscode.cpptools` 或按语言分别指定 |
| 2 | `vscode-clangd` 已安装，但本机**任何路径下都没有 `clangd.exe`** | 【实测】插件装了、二进制没有 | 二选一：卸载 clangd 插件（保留 cpptools），或安装 clangd 二进制并停用 cpptools 的 IntelliSense（两者同时开会互相冲突） |
| 3 | `editor.formatOnSave` 与 `files.autoSave` **均未配置**，但 `cmake.saveBeforeBuild`、`makefile.saveBeforeBuildOrConfigure` 为 `true` | 【实测】半自动状态 | 构建前会自动存盘，但不会自动格式化；教学场景建议显式补齐，见 §2.7 |

此外，本机 MSYS2 UCRT64 工具链状态：

```
OK   g++.exe            OK   gdb.exe
OK   cmake.exe          OK   ninja.exe        OK   qtpaths.EXE
MISS clangd.exe         MISS clang-tidy.exe   MISS clang-format.exe
MISS mingw32-make.exe   MISS make.exe         MISS clang++.exe
```

【实测】`C:\msys64\{ucrt64,clang64,mingw64,usr}\bin` 与 `C:\Program Files\LLVM\bin` 全部检查过，均无 clang 系二进制。这意味着：clangd 插件、cpptools 的 clang-tidy 集成、Makefile Tools 的默认 make 目前都**无法真正工作**。补装命令见 §5。

---

## 1. 环境快照

### 1.1 C++ 直接相关插件清单

| 插件 | 名称 | 版本 | 功能类别 |
|---|---|---|---|
| `ms-vscode.cpptools` | C/C++ | 1.34.4 | 语言服务 + 调试 + 格式化 + 静态分析 |
| `ms-vscode.cpptools-themes` | C/C++ Themes | 2.0.0 | 主题（0 配置项） |
| `ms-vscode.cpptools-extension-pack` | C/C++ Extension Pack | 1.5.1 | 扩展包（0 配置项） |
| `ms-vscode.cpp-devtools` | C/C++ DevTools | 0.6.18 | 代码编辑辅助工具 |
| `llvm-vs-code-extensions.vscode-clangd` | clangd | 0.6.0 | 语言服务（LSP） |
| `ms-vscode.cmake-tools` | CMake Tools | 1.24.42 | 构建系统 + 调试集成 |
| `ms-vscode.makefile-tools` | Makefile Tools | 0.12.17 | 构建系统 + 调试集成 |
| `theqtcompany.qt-core` | Qt Core | 1.16.0 | Qt 通用支持 |
| `theqtcompany.qt-cpp` | Qt C++ | 1.16.0 | Qt C++ 支持 |
| `theqtcompany.qt-ui` | Qt UI | 1.16.0 | `.ui` 文件/Designer |
| `theqtcompany.qt-qml` | Qt Qml | 1.16.0 | QML 语言服务/调试 |
| `theqtcompany.qt-cpp-pack` | Qt C++ Extension Pack | 1.1.0 | 扩展包（0 配置项） |
| `tonka3000.qtvsctools` | Qt tools | 0.11.0 | Qt Creator/natvis 集成 |

### 1.2 辅助性插件清单

| 插件 | 名称 | 版本 | 功能类别 |
|---|---|---|---|
| `tal7aouy.rainbow-bracket` | Rainbow Brackets | 1.0.2 | 括号匹配（**已废弃**，见 §2.6） |
| `usernamehw.errorlens` | Error Lens | 3.28.0 | 诊断呈现 |
| `shardulm94.trailing-spaces` | Trailing Spaces | 0.4.4 | 行尾空白 / 保存时清理 |
| `christian-kohler.path-intellisense` | Path Intellisense | 2.10.0 | `#include` 路径补全 |
| `ionutvmi.path-autocomplete` | Path Autocomplete | 1.26.0 | `#include` 路径补全（**与上者功能重叠**） |
| `cbrevik.toggle-format-on-save` | Toggle Format on Save | 0.2.0 | 保存时格式化的快捷开关（0 配置项） |
| `vscodevim.vim` | Vim | 1.32.4 | 编辑模式（111 配置项） |
| `ms-vscode-remote.remote-wsl` | WSL | 0.104.3 | Linux 环境下编译调试 |
| `ms-vscode-remote.remote-ssh` | Remote - SSH | 0.128.0 | 远程 Linux 编译调试 |
| `ms-azuretools.vscode-containers` | Container Tools | 2.5.2 | 容器化构建环境 |

---

## 2. 按功能分类详解

### 2.1 语言服务 / 代码补全 / 静态分析

#### 2.1.1 `ms-vscode.cpptools`（C/C++ 1.34.4）

**用途**：微软官方 C/C++ 主力扩展，提供四块能力：① IntelliSense 语义补全与悬浮提示；② 调试适配器（`cppdbg` 用于 gdb/lldb，`cppvsdbg` 用于 MSVC）；③ 基于 clang-format 或 VC 格式的格式化；④ clang-tidy 静态分析集成。共声明 **164 个配置项**（含性能资源池、VC 格式等外围项），下面按功能列出与日常强相关的部分，完整前缀清单见附录 B。

**(a) 引擎与核心行为**

| 配置项 | 默认值 | 含义 | 本机 | 建议 |
|---|---|---|---|---|
| `C_Cpp.intelliSenseEngine` | `"default"` | 语义引擎开关。`default` 用真正的编译器语义，`disabled` 退化为仅 Tag Parser（只有语法高亮与粗略跳转） | `"default"`【实测】 | 保持 `default` |
| `C_Cpp.autocomplete` | `"default"` | 补全提供者开关。关掉后只剩词补全，还须另行设置 `editor.wordBasedSuggestions` | 未设置 | 保持默认 |
| `C_Cpp.errorSquiggles` | `"enabledIfIncludesResolve"` | 何时画红色波浪线。"头文件解析成功才报错"，可避免误报 | 未设置 | 教学推荐保持默认，减少"配错了满屏红"的困扰 |
| `C_Cpp.formatting` | `"default"` | 格式化引擎（切换到 clang-format 或 vcFormat） | 未设置 | 若用 `.clang-format` 文件，保持 default 即可 |
| `C_Cpp.loggingLevel` | `"Error"` | 输出面板日志详细度：None<Error<Warning<Information<Debug | 未设置 | 排错时临时调到 `Debug` |
| `C_Cpp.updateChannel` | — | **该键在 1.34.4 中已不再声明** | `"Insiders"` 【实测】 | 【注意】历史遗留的无效键，会被 VS Code 标为"未知配置"，建议删除 |

**(b) 编译配置（`C_Cpp.default.*`，等价于写进 `c_cpp_properties.json`）**

这一组是「找不到头文件」「语言标准不对」类问题的总开关。所有键的含义一致：当 `c_cpp_properties.json` 里没写、或写成 `${default}` 时，用这里的值兜底。

| 配置项 | 默认值 | 含义与作用 |
|---|---|---|
| `C_Cpp.default.compilerPath` | `null` | **最重要**。指定真实编译器路径后，cpptools 会向它查询系统头文件搜索路径与内置宏，一次性解决标准库找不到的问题 |
| `C_Cpp.default.cppStandard` / `cStandard` | `null` | 语言标准，如 `c++20`、`c17` |
| `C_Cpp.default.intelliSenseMode` | `null` | 编译器 ABI 模拟模式（如 `windows-gcc-x64`）。留空时由 `compilerPath` 自动推断 |
| `C_Cpp.default.includePath` | `null` | 额外头文件搜索路径。**通常不应**包含系统头文件，那部分交给 `compilerPath` 自动获取 |
| `C_Cpp.default.compileCommands` | `[""]` | 编译数据库路径。与 CMake Tools 联用时由 CMake 生成，是比 `includePath` 更可靠的方案 |
| `C_Cpp.default.configurationProvider` | `null` | 由谁提供配置。设为 `ms-vscode.cmake-tools` 后完全由 CMake 驱动，不必手写 `includePath` |
| `C_Cpp.default.defines` | `null` | 预处理器宏定义 |
| `C_Cpp.default.compilerArgs` | `null` | 附加编译器参数（用于向 IntelliSense 传递 `-m64` 等开关） |
| `C_Cpp.default.forcedInclude` | `null` | 强制在每个翻译单元前插入的头文件 |
| `C_Cpp.default.systemIncludePath` | `null` | 显式覆盖系统包含路径（一般不设） |
| `C_Cpp.default.mergeConfigurations` | `false` | 是否把多个配置合并解析 |
| `C_Cpp.default.enableConfigurationSquiggles` | `true` | 是否对 `c_cpp_properties.json` 自身报错 |
| `C_Cpp.default.recursiveIncludes.{order,priority,reduce}` | `null` | 递归包含时搜索条件的顺序/优先级/去重策略 |
| `C_Cpp.default.browse.path` | `null` | Tag Parser 的搜索根（退化为 `Tag Parser` 时的兜底） |
| `C_Cpp.default.browse.limitSymbolsToIncludedHeaders` | `true` | 只索引真正被引用的头文件 |
| `C_Cpp.default.browse.databaseFilename` | `null` | 符号数据库落盘位置 |
| `C_Cpp.default.dotConfig` / `customConfigurationVariables` | `null` | Linux Kconfig / 自定义变量 |
| `C_Cpp.default.windowsSdkVersion` / `macFrameworkPath` | `null` | 平台专有（本机 Windows 只用前者） |

**(c) 静态分析：`C_Cpp.codeAnalysis.clangTidy.*`**

| 配置项 | 默认值 | 含义 |
|---|---|---|
| `enabled` | `false` | 总开关，默认关闭 |
| `config` | `null` | 内联的 YAML/JSON 配置。为空时 clang-tidy 会逐级向上找 `.clang-tidy` |
| `fallbackConfig` | `null` | 无配置文件时的兜底配置 |
| `checks.enabled` / `checks.disabled` | `null` | 追加启用/禁用的检查项，优先级低于配置文件 |
| `path` | `null` | clang-tidy 可执行文件路径；留空则用插件内置版本 |
| `args` | `null` | 额外命令行参数，优先级最高 |
| `headerFilter` | `null` | 只对匹配该正则的头文件输出诊断（支持 `${workspaceFolder}`） |
| `useBuildPath` | `false` | 传 `-p=<build>` 而非把编译参数接在 `--` 后 |
| `runAutomatically` | `true` | 打开/保存文件后自动跑 |
| `updateDelay` | `2000` | `files.autoSave=afterDelay` 时的分析延迟（ms） |
| `maxConcurrentThreads` / `maxMemory` | `null` | 并发数/内存上限，空值时继承全局 `C_Cpp.*` 同名项 |
| `codeAction.formatFixes` | `true` | 「Fix」后是否重新格式化改动行 |
| `codeAction.showDisable` / `showDocumentation` / `showClear` | `true`/`true`/`AllAndAllTypeAndThis` | 快速修复菜单里是否显示"禁用此检查""查看文档""清理" |
| `C_Cpp.codeAnalysis.exclude` | `{}` | 排除的 glob 路径，继承 `files.exclude` 与 `C_Cpp.files.exclude` |

【注意】本机 **没有 `clang-tidy.exe`**，但可以依赖 cpptools **内置的** clang-tidy（`path` 留空即可）。若希望它与本机 GCC 行为一致，则应按 §5 安装后再显式指定 `path`。

**(d) 补全/提示增强**

| 配置项 | 默认值 | 含义 |
|---|---|---|
| `C_Cpp.autocompleteAddParentheses` | `false` | 补全函数调用时自动补 `(`，是否补 `)` 由 `editor.autoClosingBrackets` 决定 |
| `C_Cpp.suggestSnippets` | `true` | 是否提供代码片段（如 `for` 补全整段循环） |
| `C_Cpp.hover` | `"default"` | 悬浮提示开关 |
| `C_Cpp.simplifyStructuredComments` | `true` | 悬浮/补全只显示结构化注释的关键标签（配合下方 sectionTags） |
| `C_Cpp.doxygen.sectionTags` | 11 个标签 | 哪些 Doxygen 标签参与展示 |
| `C_Cpp.inlayHints.autoDeclarationTypes.enabled` | `false` | 为 `auto` 变量在行内标出推导类型 — **教学强烈推荐开** |
| `C_Cpp.inlayHints.parameterNames.enabled` | `false` | 在实参位置提示形参名 |
| `C_Cpp.inlayHints.parameterNames.suppressWhenArgumentContainsName` | `true` | 实参文字已包含形参名时不重复提示 |
| `C_Cpp.inlayHints.referenceOperator.enabled` | `false` | 标出按非常量引用传参的 `&` |
| `C_Cpp.inlayHints.*.showOnLeft` / `showSpace` / `hideLeadingUnderscores` | 各异 | 提示的显示位置与格式细节 |
| `C_Cpp.refactoring.includeHeader` | `"always"` | 执行"创建声明/定义"重构时自动补 include |
| `C_Cpp.workspaceSymbols` | `"Just My Code"` | `Go to Symbol in Workspace` 的搜索范围（另一个值 `All`） |
| `C_Cpp.codeFolding` | `"enabled"` | 由语言服务提供折叠区域 |

**(e) 资源与性能**

`C_Cpp.maxCachedProcesses`、`maxConcurrentThreads`、`maxMemory`（全局；空 = 分别用 2×逻辑核数 / 逻辑核数 / 系统空闲内存）、`C_Cpp.intelliSenseCacheSize`（默认 5120 MB，0 表示禁用 PCH 缓存）、`C_Cpp.intelliSenseMemoryLimit`（4096 MB，进程超限后被重启）、`C_Cpp.intelliSenseUpdateDelay`（1000 ms）、`C_Cpp.workspaceParsingPriority`（默认 `highest`，若笔记本风扇狂转可调到 `medium`）。

---

#### 2.1.2 `llvm-vs-code-extensions.vscode-clangd`（0.6.0）

**用途**：把 LLVM 官方的 clangd 语言服务器接入 VS Code，提供补全、跳转、悬浮、诊断、重构。17 个配置项：

| 配置项 | 默认值 | 含义 | 建议 |
|---|---|---|---|
| `clangd.enable` | `true` | 是否启用语言服务器 | 未安装 clangd 时应设为 `false` |
| `clangd.path` | `"clangd"` | clangd 可执行文件路径 | 安装后显式写绝对路径 |
| `clangd.arguments` | `[]` | 传给 clangd 的命令行参数（如 `--background-index`、`--query-driver=`） | MSYS2 场景常需 `--query-driver=C:/msys64/ucrt64/bin/g++.exe` |
| `clangd.fallbackFlags` | `[]` | **找不到编译数据库时**兜底的编译参数，例如 `["-std=c++20"]` | 教学单文件项目的关键项 |
| `clangd.checkUpdates` | `false` | 启动时检查语言服务器更新 | 建议 `false`（避免联网等待） |
| `clangd.detectExtensionConflicts` | `true` | 检测并提示冲突扩展 | 保持 `true` |
| `clangd.serverCompletionRanking` | `true` | 由服务端排序补全项（更准但更慢） | 机器快则开 |
| `clangd.semanticHighlighting` | `true` | **已废弃**（改用 `editor.semanticHighlighting.enabled`） | 忽略 |
| `clangd.inactiveRegions.opacity` / `useBackgroundHighlight` | `0.55` / `false` | `#if` 失效区域的显示方式 | 教学推荐开 `useBackgroundHighlight` |
| `clangd.onConfigChanged` | `"prompt"` | `.clangd` 配置文件变化时的行为（clangd 12+ 可自重载） | 保持 |
| `clangd.onConfigChangedForceEnable` | `false` | 无视版本强制启用上面的提示 | 保持 `false` |
| `clangd.restartAfterCrash` | `true` | 崩溃后自动重启（最多 4 次） | 保持 |
| `clangd.trace` | `null` | 输出 chrome trace-viewer 格式的性能追踪文件 | 排错时临时开 |

【注意】clangd 扩展**不提供调试器**（实测 `contributes.debuggers` 为空）。即便启用 clangd 做语言服务，**调试仍然要用 cpptools 的 `cppdbg`**。

---

#### 2.1.3 cpptools 与 clangd 的取舍

两者同为语言服务器，同时打开会导致重复诊断、重复补全。选择矩阵：

| 维度 | cpptools | clangd |
|---|---|---|
| 安装成本 | 已装、开箱即用（内含 bundled clang-format/clang-tidy） | 插件已装，**但本机无 clangd 二进制，需另行安装**（约 100 MB+） |
| 配置方式 | `c_cpp_properties.json` 或 CMake 驱动 | 依赖 `compile_commands.json` / `compile_flags.txt` |
| 调试 | 自带 `cppdbg` / `cppvsdbg` | 无，需配合 cpptools |
| 诊断质量 | 良好 | 通常更接近 clang 真实报错，模板错误信息更佳 |
| 上手难度 | 低，GUI 友好 | 中，需要理解编译数据库 |

【建议】**教学场景（C/C++ 程序设计课）选 cpptools** —— 学生机器无需额外安装 100 MB+ 的 clang 工具链；把 `clangd.enable` 设为 `false` 并禁用该扩展，避免学生被重复诊断困扰。科研或个人项目若追求 clang 级别的诊断质量，再启用 clangd。

---

#### 2.1.4 `ms-vscode.cpp-devtools`（0.6.18）

用途：C/C++ 编辑辅助组件（由 CMake Tools 依赖引入），提供符号引用上限、CMake 诊断工具等。4 个配置项：

| 配置项 | 默认值 | 含义 |
|---|---|---|
| `enableCppCodeEditingTools` | `true` | 启用 C++ 代码编辑工具集 |
| `enableCMakeGetDiagnosticsTool` | `true` | 启用 CMake 诊断获取工具 |
| `symbolReferencesLimit` | `25` | 单次请求返回的符号引用数量上限 |
| `suppressMscpplsPromotion` | `false` | 是否关闭"安装 Copilot CLI 版 C++ 语言服务器"的推荐提示 |

【建议】教学机房建议把 `suppressMscpplsPromotion` 设为 `true`，避免弹出无关推广。

#### 2.1.5 扩展包与主题

- `ms-vscode.cpptools-extension-pack`：**不含配置**，作用是批量安装 `cpptools` + `cpptools-themes` + `cpp-devtools` + `cmake-tools`。
- `ms-vscode.cpptools-themes`：纯 UI 主题（0 配置项），为 C/C++ 提供配套配色，不影响功能。

---

### 2.2 编译器 / 构建系统

#### 2.2.1 `ms-vscode.cmake-tools`（1.24.42）

**用途**：CMake 项目的一站式支持——配置（configure）、构建（build）、调试/运行、CTest 集成、`compile_commands.json` 导出，并向 cpptools 提供 IntelliSense 配置。声明 **104 个配置项**，按下表分组。

**(a) 可执行文件与基础路径**

| 配置项 | 默认值 | 含义 |
|---|---|---|
| `cmake.cmakePath` | `"cmake"` | cmake 可执行文件名或路径 |
| `cmake.ctestPath` / `cpackPath` | `null` | 留空时从 `cmake.cmakePath` 推断（官方建议留空） |
| `cmake.sourceDirectory` | `${workspaceFolder}` | `CMakeLists.txt` 所在根目录，可给数组 |
| `cmake.buildDirectory` | `${workspaceFolder}/build` | 构建产物目录 |
| `cmake.generator` | `null` | 指定生成器（如 `"Ninja"`、`"MinGW Makefiles"`） |
| `cmake.preferredGenerators` | `[]` | 生成器优先级列表，按顺序尝试 |
| `cmake.shell` | `null` | 指定运行命令的 shell（如 MSYS2 Bash）；`null` 用默认 |
| `cmake.installPrefix` / `platform` / `toolset` | `null` | 安装前缀 / 平台 / 工具集 |

**(b) 自动触发时机（一组最容易"意外卡顿"的开关）**

| 配置项 | 默认值 | 含义 | 建议 |
|---|---|---|---|
| `configureOnOpen` | `true` | 打开文件夹即自动 configure | 【实测】本机 `true`；保留 |
| `configureOnEdit` | `true` | 保存 `CMakeLists.txt` 后自动 configure | 保留 |
| `automaticReconfigure` | `true` | 换 kit/preset 后自动重配 | 保留 |
| `saveBeforeBuild` | `true` | 构建前先保存全部打开文件 | 保留 — 这是避免"改了没重新编译"的关键 |
| `buildBeforeRun` | `true` | 运行前先构建 | 保留 |
| `clearOutputBeforeBuild` | `true` | 每次构建清空输出面板 | 保留 |
| `skipConfigureIfCachePresent` | `null` | 已有 CMakeCache 时跳过 configure | 大项目可选 `true` 提速 |
| `autoDetectSourceDirectory` | `true` | 根目录无 `CMakeLists.txt` 时，自动探测子目录里的唯一一个 | 保留 |
| `enableAutomaticKitScan` | `true` | 未选 kit 时自动扫描编译器 | 教学可保留；kit 列表乱时可关 |

**(c) 参数与环境**

`cmake.configureArgs` / `buildArgs` / `buildToolArgs` / `ctestArgs` / `cpackArgs`（各自对应的附加命令行参数）、`cmake.configureSettings`（传给 `-D` 的变量，**仅 kits 模式生效**）、`cmake.environment` / `buildEnvironment` / `configureEnvironment` / `testEnvironment`（环境变量注入）、`cmake.parallelJobs`（默认 0 = 自动按 CPU 数；设为 1 会省略 `-j`）。

**(d) 编译数据库（与 cpptools/clangd 联动的枢纽）**

| 配置项 | 默认值 | 含义 |
|---|---|---|
| `cmake.exportCompileCommandsFile` | `true` | 生成 `compile_commands.json` |
| `cmake.copyCompileCommands` | `null` | configure 成功后把该文件复制到指定位置 |
| `cmake.mergedCompileCommands` | `null` | 递归合并构建目录下的所有 `compile_commands.json` |
| `cmake.loadCompileCommands` | `true` | 读取该文件以支持单文件编译 |

**(e) 输出解析与诊断**

`cmake.parseBuildDiagnostics`（`true`，把编译器输出解析成"问题"面板条目）、`cmake.enabledOutputParsers`（默认 `cmake,gcc,gnuld,msvc,ghs,diab`）、`cmake.additionalBuildProblemMatchers`（挂载 clang-tidy/cppcheck 等自定义诊断的正则）、`cmake.outputLogEncoding`（`auto`，中文 g++ 报错乱码时的调节阀门）、`cmake.revealLog`（`always`）、`cmake.loggingLevel`（`info`）。

**(f) CTest / 测试资源管理器**

`cmake.ctest.testExplorerIntegrationEnabled`（`true`）、`cmake.ctest.allowParallelJobs`（`false`，并行跑测试输出可能串扰）、`cmake.ctest.parallelJobs`（0 = 跟随 `cmake.parallelJobs`）、`cmake.ctestDefaultArgs`（`-T test --output-on-failure`）、`cmake.ctest.failurePatterns`（失败详情提取正则）、`cmake.ctest.debugLaunchTarget`（调试某个测试时启用的构建目标）、`cmake.ctest.testSuiteDelimiter`（按分隔符在测试资源管理器里把测试分层成树）。

**(g) 其他**

`cmake.useCMakePresets`（`auto`，启用 `CMakePresets.json` 后 kits/variants 与部分 settings 会被忽略）、`cmake.debugConfig`（调试目标时的调试配置模板；官方说明：一旦在其中指定了 `type`，就会跳过自动探测、只由目标生成 `program`/`cwd`/`name` 三项最小配置，其余字段取自该模板）、`cmake.launchBehavior`（`reuseTerminal`）、`cmake.mingwSearchDirs`（**已废弃**，改用 `cmake.additionalCompilerSearchDirs`）、`cmake.additionalCompilerSearchDirs` / `additionalKits` / `showSystemKits` / `removeStaleKitsOnScan`（kit 扫描控制）、`cmake.options.statusBarVisibility`（默认 `hidden`，教学时建议改 `visible`，方便在状态栏直接切换目标）、`cmake.pinnedCommands`、`cmake.setBuildTargetSameAsLaunchTarget`（`false`，建议教学时设 `true`）。

**本机现状**【实测】工作区 `.vscode/settings.json`：

```jsonc
"cmake.sourceDirectory": "D:/Courses/cpp/cpp-coding-2026-0/0-intro/guess-number-qt",
"cmake.buildDirectory": "${workspaceFolder}/build",
"cmake.configureSettings": { "CMAKE_EXPORT_COMPILE_COMMANDS": "ON" }
```
用户级另有 `cmake.configureOnOpen: true`、`cmake.showOptionsMovedNotification: false`。

【建议】有了 `cmake.exportCompileCommandsFile`（默认已 `true`）就不需要再用 `configureSettings` 手动传 `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`；两者保留其一即可，避免重复。

#### 2.2.2 `ms-vscode.makefile-tools`（0.12.17）

**用途**：为 `Makefile` 项目提供 IntelliSense 配置、构建、运行/调试。核心机制是**用 `make` 的一次 dry-run 反推出每个源文件的真实编译命令**，从而生成 `compile_commands.json`。31 个配置项：

| 配置项 | 默认值 | 含义 |
|---|---|---|
| `makefile.makePath` | `"make"` | make 可执行文件路径 |
| `makefile.makefilePath` | `null` | 项目 Makefile 路径 |
| `makefile.makeDirectory` | `null` | 传给 make 的 `-C` 目录 |
| `makefile.buildLog` | `null` | 直接读构建日志以**跳过 dry-run** |
| `makefile.compileCommandsPath` | `null` | 编译数据库输出位置 |
| `makefile.dryrunSwitches` | `["--always-make","--keep-going","--print-directory"]` | dry-run 所用参数 |
| `makefile.ignoreDirectoryCommands` | `true` | 不解析 `cd`/`pushd`/`popd` |
| `makefile.phonyOnlyTargets` | `false` | 只显示伪目标 |
| `makefile.saveBeforeBuildOrConfigure` | `true` | 构建/配置前先保存 |
| `makefile.buildBeforeLaunch` | `true` | 调试/运行前先构建 |
| `makefile.configureOnOpen` / `configureOnEdit` / `configureAfterCommand` | `null` / `true` / `true` | 三种自动重新配置的触发时机（打开时 / 编辑 Makefile 时 / 变更后） |
| `makefile.launchConfigurations` / `defaultLaunchConfiguration` | `[]` / `null` | 运行/调试目标的自定义委托 |
| `makefile.additionalCompilerNames` / `excludeCompilerNames` | `[]` / `[]` | 编译器识别白/黑名单 |
| `makefile.preConfigureScript` / `postConfigureScript`（及其 `*Args`、`always*` 变体） | `null` | 配置前后运行的脚本 |
| `makefile.extensionLog` / `buildLog` / `configurationCachePath` / `extensionOutputFolder` | 各异 | 日志与缓存落盘位置 |
| `makefile.loggingLevel` | `"Normal"` | 日志详细度 |
| `makefile.panel.visibility` | `null` | 项目大纲面板的显示控制 |
| `makefile.safeCommands` | `[]` | 允许安全替换的命令白名单 |

【注意】本机**没有 `make.exe` / `mingw32-make.exe`**，该扩展当前完全无法工作。若课程要讲 Makefile，必须先按 §5 安装 `mingw-w64-ucrt-x86_64-make`；若只用 CMake，可禁用此扩展以减少启动开销。

#### 2.2.3 cpptools 自带的 `cppbuild` 任务类型

cpptools 向 `tasks.json` 注册了 `cppbuild` 任务类型，适合**不建 CMake 工程的单文件练习**。【实测】本机工作区 `.vscode/tasks.json`：

```jsonc
{
  "type": "cppbuild",
  "command": "C:\\msys64\\ucrt64\\bin\\g++.exe",
  "args": ["-fdiagnostics-color=always", "-g", "-std=c++20",
           "${file}", "-o", "${fileDirname}\\${fileBasenameNoExtension}.exe"],
  "options": { "cwd": "${fileDirname}" },
  "problemMatcher": ["$gcc"],
  "group": { "kind": "build", "isDefault": true }
}
```

这是好的基线，但缺少 `-Wall -Wextra` 与 `-fexec-charset=UTF-8`（Windows 终端中文乱码的常见诱因）。改进版见 §4.3。

#### 2.2.4 三种构建方式怎么选

| 场景 | 推荐 | 理由 |
|---|---|---|
| 单文件作业（`hello.cpp`） | `cppbuild` 任务 + `g++` 直接编译 | 零配置，Ctrl+Shift+B 出结果 |
| 多文件 / 有第三方库 | CMake Tools | 自动生成 `compile_commands.json`，IntelliSense 与构建共用同一套真相 |
| 必须维护 Makefile | Makefile Tools（需先装 make） | dry-run 反推编译命令，配置成本低 |

---

### 2.3 调试

调试适配器由 **cpptools** 提供（实测 `debuggers: cppdbg, cppvsdbg`），Qt 侧的 `qt-cpp` 也注册了 `cppdbg`、`qt-qml` 注册了 `qml` 调试器。

| 相关配置项 | 默认值 | 含义 |
|---|---|---|
| `C_Cpp.debugShortcut` | `true` | 在 C++ 编辑器标题栏显示「运行调试」按钮与「添加调试配置」齿轮 |
| `C_Cpp.debugger.useBacktickCommandSubstitution` | `false` | 是否用已被淘汰的反引号做 shell 命令替换（保持 `false`） |
| `cmake.debugConfig` | `null` | CMake Tools 生成调试配置时的模板 |
| `cmake.ctest.debugLaunchTarget` | `null` | 调试单个单元测试时使用的目标 |
| `makefile.defaultLaunchConfiguration` | `null` | Makefile 项目的全局调试器设置 |

关键 `launch.json` 字段不属于 settings，但属于"推荐用法"，示例见 §4.4。本机 gdb 路径【实测】`C:\msys64\ucrt64\bin\gdb.exe`（存在）。

---

### 2.4 Qt 开发

本机 Qt 版本【实测】：用户级设置了 `qt-core.additionalQtPaths`，指向 `C:\msys64\ucrt64\bin\qtpaths.EXE`，名称标注为 **Qt-6.11.2-win32-g++-x86_64_from_PATH**。

| 插件 | 配置项 | 默认值 | 含义 / 本机状态 |
|---|---|---|---|
| `qt-core` | `additionalQtPaths` | `[]` | 【实测】已指向 UCRT64 的 qtpaths.EXE，这是 Qt 扩展定位 Qt 安装的入口 |
| | `qtInstallationRoot` | `""` | Qt 安装根目录；填了就不再逐项登记 |
| | `defaultProjectDirectory` | `""` | 新建项目的默认目录 |
| | `enableQrcEditor` | `true` | 启用 `.qrc` 资源文件专用编辑器 |
| | `doNotAskForDefaultQtInstallationRoot` / `doNotAskForVCPKG` | `false` | 关闭两类启动询问 |
| | `showWelcomePageOnActivation` | `true` | 激活时显示欢迎页（教学录屏时可关） |
| | `openOnlineDocumentationInExternalBrowser` | `false` | 文档在外部浏览器打开 |
| `qt-cpp` | `disableAutoKitGenerationOnOpen` | `false` | 是否在启动时自动扫描并更新 `cmake-kits.json` |
| | `doNotAskForCMakePath` / `doNotWarnMissingSourceDir` / `doNotWarnOutdatedCMakeTools` | `false` | 三类提示的静音开关 |
| `qt-ui` | `customWidgetsDesignerExePath` | `""` | 自定义 Qt Widgets Designer 可执行文件路径 |
| `qt-qml` | `qmlls.enabled` | `true` | 启用 QML 语言服务器 |
| | `qmlls.customExePath` / `customArgs` / `customDocsPath` | `""` / `[]` / `""` | 自定义 qmlls 的路径、参数、文档路径 |
| | `qmlls.additionalImportPaths` | `[]` | 额外 QML 模块路径（以 `-I` 传入） |
| | `qmlls.useQmlImportPathEnvVar` / `useNoCMakeCalls` / `verboseOutput` / `traceLsp` | `false` / `false` / `false` / `"off"` | 环境变量与调试开关 |
| | `preview.additionalBuildDirs` / `preview.args` | `[]` / `[]` | QML 预览的搜索目录与启动参数 |
| | `doNotAskForQmllsDownload` | `false` | 关闭 qmlls 下载询问（离线环境建议设 `true`） |
| `qtvsctools` | `searchMode` | `"cmake"` | Qt 探测模式 |
| | `injectNatvisFile` | `true` | **自动把 Qt 的 natvis.xml 注入 launch.json**，让 QString/QList 等在调试器中可读显示 |
| | `visualizerFile` | `""` | 指定替代的 natvis 文件（可给 URL） |
| | `creator` / `extraSearchDirectories` | `""` / `[]` | Qt Creator 路径 / 额外工具搜索目录 |
| | `loglevel` | `"none"` | 日志级别 |
| | `useExternalBrowser` | `false` | 外部浏览器打开 Qt 帮助 |

【建议】`qtvsctools.injectNatvisFile` 保持 `true`；它与官方 `qt-cpp` 功能有重叠，若两者冲突（例如 CMake kit 列表重复），可禁用 `qtvsctools` 保留官方套件。

另外【实测】用户设置里 `workbench.editorAssociations` 把 `*.qrc` 关联到 `qt-core.qrcEditor`、`*.ui` 保持 `default` —— 即 `.ui` 不在 Designer 中打开，如需双击打开 Designer 需改为 `qt-ui.qtUiEditor`。

---

### 2.5 格式化

本机**未安装**专用的 clang-format 扩展（实测 `xaver.clang-format` 未安装），因此格式化能力来自两处：

**(a) cpptools 内置的 clang-format 包装（`C_Cpp.clang_format_*`）**

| 配置项 | 默认值 | 含义 |
|---|---|---|
| `C_Cpp.clang_format_style` | `"file"` | 编码风格。可用 `Visual Studio`/`LLVM`/`Google`/`Chromium`/`Mozilla`/`WebKit`/`Microsoft`/`GNU`；`file` 表示从当前目录或父目录的 `.clang-format` 读取；也支持 `file:<路径>` |
| `C_Cpp.clang_format_fallbackStyle` | `"Visual Studio"` | 指定 `file` 但找不到 `.clang-format` 时的兜底风格 |
| `C_Cpp.clang_format_path` | `null` | clang-format 可执行文件路径；**留空时先用 PATH 里的，否则用插件内置的** |
| `C_Cpp.clang_format_sortIncludes` | `null` | 为 `true`/`false` 时**覆盖** `.clang-format` 里 `SortIncludes` 的设定，强制决定是否重排 `#include` 顺序 |

【注意】本机没有 `clang-format.exe`，但 cpptools **自带** clang-format，留空 `path` 即可正常工作 —— 这也是当前唯一可用的格式化通道。

**(b) cpptools 的 VC 格式引擎（`C_Cpp.vcFormat.*`，共约 60 项）**

不依赖任何外部二进制，纯内置。分三组：

- **`vcFormat.indent.*`（缩进）**：`namespaceContents`(true)、`caseContents`(true)、`caseLabels`(false)、`caseContentsWhenBlock`(false)、`accessSpecifiers`(false)、`braces`(false)、`lambdaBracesWhenParameter`(true)、`gotoLabels`(`oneLeft`)、`preprocessor`(`leftmostColumn`)、`withinParentheses`(`indent`)、`multiLineRelativeTo`(`innermostParenthesis`)、`preserveComments`(false)、`preserveWithinParentheses`(false)。**缩进量统一取自 `editor.tabSize`**。
- **`vcFormat.newLine.*`（换行）**：`beforeCatch`(true)、`beforeElse`(true)、`beforeWhileInDoWhile`(false)、`beforeOpenBrace.{block,function,lambda,namespace,type}`(均 `ignore`)、`closeBraceSameLine.{emptyFunction,emptyType}`(false)、`scopeBracesOnSeparateLines`(false)。
- **`vcFormat.space.*`（空格）**：`afterComma`(true)、`beforeComma`(false)、`afterKeywordsInControlFlowStatements`(true)、`aroundAssignmentOperator`/`aroundBinaryOperator`/`aroundTernaryOperator`(`insert`)、`beforeFunctionOpenParenthesis`(`remove`)、`pointerReferenceAlignment`(`left`)、`removeAroundMemberOperators`(true)、`withinXXX` 系列等。
- **`vcFormat.wrap.preserveBlocks`**：`oneLiners`。

【建议】教学班统一代码风格时，优先用 `.clang-format` 文件（学生换机器也一致），而不是在每个人 settings.json 里写 60 个 vcFormat 项。示例见 §4.5。

---

### 2.6 括号匹配与缩进可视化

本类含三层，且本机存在**重复启用**的情况。

**(a) VS Code 内建（推荐主力）**【实测】已启用且做了深度配色：

```jsonc
"editor.bracketPairColorization.enabled": true,
"editor.guides.bracketPairs": true,
"editor.bracketPairGuide.background1..6": …      // 已配
"editorBracketHighlight.foreground1..6": …       // 已配 6 色 + unexpectedBracket 红
```

含义：`bracketPairColorization` 按嵌套层级给括号上色；`guides.bracketPairs` 显示连接配对的竖导线；`unexpectedBracket` 用于孤立括号告警。

**(b) `tal7aouy.rainbow-bracket`（Rainbow Brackets 1.0.2）**——17 个配置项，本机**已逐项配置**：

| 配置项 | 默认值 | 本机值【实测】 | 含义 |
|---|---|---|---|
| `consecutivePairColors` | `["()","[]","{}",[三色],异常色]` | 已自定义 6 色 + `#B00020` | 连续模式下，括号对与其共用色组 |
| `independentPairColors` | 三组各自色循环 | `()`/`[]`/`{}` 各自一套 6 色 | 独立模式下每种括号独立取色 |
| `colorMode` | `"Consecutive"` | 未设置（走默认） | 上述两种模式切换 |
| `forceIterationColorCycle` | `false` | 未设置 | 非嵌套时是否也换色 |
| `forceUniqueOpeningColor` | `false` | 未设置 | 保证相邻开括号颜色不同 |
| `highlightActiveScope` | `false` | 未设置 | 高亮当前作用域 |
| `showBracketsInGutter` / `showBracketsInRuler` / `rulerPosition` | `false` / `false` / `"Center"` | 未设置 | 在装订线/标尺显示作用域 |
| `showVerticalScopeLine` / `showHorizontalScopeLine` | `true` / `true` | 未设置 | 作用域竖线/横线 |
| `scopeLineRelativePosition` | `true` | 未设置 | 竖线起始位置随缩进还是固定在第 0 列 |
| `activeScopeCSS` / `scopeLineCSS` | CSS 串 | 未设置 | 作用域边框样式，`{color}` 指代当前括号色 |
| `excludedLanguages` | `[]` | 未设置 | 排除的语言 |
| `timeOut` | `200` | 未设置 | 用户停止输入多久后着色（0 = 关闭延迟） |
| `depreciation-notice` | `true` | **`false`**【实测】 | 是否提示"该扩展已废弃" |

【注意】该扩展自身已声明废弃，其功能已被 VS Code 内建取代。本机用 `depreciation-notice: false` 压掉了提示，结果等于**同时跑两套括号着色**（内建 colorization + Rainbow Brackets 的 decoration）。【建议】教学环境卸载或禁用 Rainbow Brackets，仅用内建 —— 更省资源且不会有 decoration 覆盖问题（Error Lens 的 `alignMessage` 文档也明确警告会与其他 decoration 冲突）。

**(c) 缩进**

【实测】用户级：`editor.insertSpaces: false`（**用 Tab 缩进**）、`editor.tabSize: 2`、`editor.detectIndentation` 未设置；`[tlaplus]` 语言特例中则显式写了 `insertSpaces: true, tabSize: 2`。

【注意】C++ 教学通常期望 4 列缩进、且作业要求"用空格而非 Tab"以免不同编辑器显示错位。当前全局 `tabSize: 2` + Tab 缩进是所有语言共享的，被 C++ 继承。建议在工作区里用 `[cpp]` 语言块覆盖（见 §4.2），**不要**动全局（全局是给 LaTeX/TLA+ 调的）。

---

### 2.7 自动保存与自动格式化

这是本次扫描发现**缺口最大**的一类：

| 机制 | 配置项 | 本机【实测】 | 说明 |
|---|---|---|---|
| 自动保存 | `files.autoSave` | **未设置**（默认 `off`） | VS Code 默认不自动保存，仅在构建/调试前由各扩展触发保存 |
| 保存时格式化 | `editor.formatOnSave` | **未设置**（默认 `false`） | 需要显式打开 |
| 保存时整理 import | `editor.codeActionsOnSave` | 仅在 `[tlaplus]` 里设过 | C/C++ 可用于 `source.fixAll` |
| 默认格式化器 | `editor.defaultFormatter` | `"GitHub.copilot-chat"` 【注意】该扩展未安装 | 见下方风险说明 |
| 保存时清尾随空格 | `trailing-spaces.trimOnSave` | `false` | 需显式打开 |
| CMake 构建前保存 | `cmake.saveBeforeBuild` | `true`（默认值） | 生效中 |
| Makefile 操作前保存 | `makefile.saveBeforeBuildOrConfigure` | `true`（默认值） | 生效中 |
| 保存/手动换 formatter | `cbrevik.toggle-format-on-save` | 已安装，0 配置项 | 提供状态栏开关（实测该扩展未声明任何配置项） |

【注意·风险最高的一条】`editor.defaultFormatter: "GitHub.copilot-chat"`：本机**未安装** Copilot Chat（实测 `~/.vscode/extensions` 中无 `github.copilot-chat`），因此在 C++ 文件上执行 `Format Document` 会提示找不到格式化器，而不是安静地什么都不做。要么删除该键，要么改成 `"[cpp]": { "editor.defaultFormatter": "ms-vscode.cpptools" }`。

补充：`trailing-spaces` 还有 `includeEmptyLines`(true)、`deleteModifiedLinesOnly`(false)、`liveMatching`(true)、`highlightCurrentLine`(true)、`regexp`(`[ \t]+`)、`syntaxIgnore`/`schemeIgnore`、`backgroundColor`/`borderColor`、`showStatusBarMessage`、`logLevel` 等项，分别控制高亮范围、是否实时匹配、只在改动行生效等行为。

---

### 2.8 诊断呈现

`usernamehw.errorlens`（3.28.0）不产生诊断，只是**把 "问题"面板的 diagnostics 直接渲染到代码行尾**。76 个配置项，关键项：

| 配置项 | 默认值 | 含义 | 建议 |
|---|---|---|---|
| `errorLens.enabled` | `true` | 总开关 | 教学推荐开启：编译错误直接贴在代码右侧，学生不必去翻输出面板 |
| `errorLens.enabledDiagnosticLevels` | `["error","warning","info"]` | 显示哪些严重级别（另有 `hint`） | 教学可仅 `["error","warning"]` 降低干扰 |
| `errorLens.followCursor` | `"allLines"` | 高亮范围（`activeLine`/`closestProblem`/`allLines`） | 默认即可 |
| `errorLens.messageEnabled` | 见文档 | 是否渲染行尾文字 | 保持 |
| `errorLens.messageBackgroundMode` / `border` / `borderRadius` / `fontSize` / `fontStyleItalic` | 各异 | 行尾消息的视觉表现 | 大字体（`editor.fontSize: 24`【实测】）下建议 `fontSize: "-3px"` 保持相对小一号 |
| `errorLens.gutterIconsEnabled` | `false` | 装订线图标 | 会占用断点图标位，建议保持 `false` |
| `errorLens.excludeBySource` | `[]` | 按来源屏蔽，如屏蔽某个 clang 检查项 | 教学时可用于临时屏蔽过于严格的告警 |
| `errorLens.delay` | `0` | 装饰延迟 | 低配机器可设 `500` |
| `errorLens.alignMessage` | `{start:0,end:0,...}` | 消息对齐。**文档明示会与其他 decoration 冲突** | 与 Rainbow Brackets 同时用时留意 |

【注意】本机 `editor.fontSize: 24`、`terminal.integrated.fontSize: 24`【实测】，属于投屏/录屏配置，Error Lens 的行尾消息随之被放大到可能溢出屏幕——建议如上设置相对字号。

---

### 2.9 `#include` 路径补全

两个插件功能高度重叠：【实测】`path-intellisense`(2.10.0) 与 `path-autocomplete`(1.26.0) **都装了**。

| Path Intellisense | 默认 | 含义 |
|---|---|---|
| `absolutePathTo` | `null` | 绝对引用的基准目录 |
| `absolutePathToWorkspace` | `true` | 绝对引用基于当前工作区 |
| `autoSlashAfterDirectory` | `false` | 补全目录后自动加 `/` |
| `mappings` | `{}` | 路径别名映射，支持 `${workspaceFolder}` |
| `showHiddenFiles` | `false` | 是否显示隐藏文件 |
| `extensionOnImport` | `false` | import 语句是否带扩展名 |
| `ignoreTsConfigBaseUrl` | `false` | 忽略 tsconfig（C++ 用不到） |

| Path Autocomplete | 默认 | 含义 |
|---|---|---|
| `triggerOutsideStrings` | `false` | 是否在字符串外也触发 |
| `useBackslash` / `useSingleBackslash` | `false` | Windows 反斜杠路径（MSYS2 场景建议都 `false`） |
| `pathMappings` | `{}` | 自定义路径映射 |
| `excludedItems` / `ignoredFilesPattern` / `ignoredPrefixes` | 空 | 排除项 |
| `includeExtension` / `enableFolderTrailingSlash` | `true` / `true` | 是否带扩展名 / 目录尾斜杠 |
| `pathSeparators` | `" \t({["` | 触发补全的分隔符 |

【建议】两者同时启用会造成**候选项重复两次**。倾向保留 `Path Intellisense`（与 VS Code 自身的建议对话框集成更好），禁用另一个；若两者都留，务必给 Path Autocomplete 设 `triggerOutsideStrings: false`，减少误触。

> 提醒：这类路径补全**只补全文件名**，不会替代 IntelliSense 对 `#include` 的语义解析。真正的头文件解析仍然依赖 §2.1.1(b) 的 `compilerPath` / `compileCommands`。

---

### 2.10 远程 / 容器开发环境

C++ 课程若要求 Linux 环境（POSIX API、pthread、valgrind），可用这三条路径，其状态【实测】如下：

| 插件 | 关键配置项 | 本机值 |
|---|---|---|
| `remote-wsl` | `remote.WSL.useShellEnvironment`(`true`)、`remote.WSL.fileWatcher.polling`(`false`，WSL1 下文件重命名失效时打开)、`fileWatcher.pollingInterval`(5000)、`downloadInBackground`(`true`)、`debug`(`false`) | 均未设置，走默认 |
| `remote-ssh` | `remote.SSH.remotePlatform`（为主机指定 `linux`/`windows`） | 【实测】`{"129.211.218.55": "linux"}` |
| `remote-ssh` | `remote.SSH.configFile`、`connectTimeout`、`defaultExtensions`、`enableAgentForwarding`、`logLevel` 等 35 项 | 其余未设置 |
| `vscode-containers` | `containers.*` 56 项 + Dockerfile 语言服务 | 未设置 |

---

## 3. 本机 C++ 相关设置逐条解读

### 3.1 用户级（`AppData\Roaming\Code\User\settings.json`）

| 设置项 | 值 | 解读 |
|---|---|---|
| `C_Cpp.intelliSenseEngine` | `"default"` | 使用完整语义引擎，正确 |
| `C_Cpp.updateChannel` | `"Insiders"` | 【注意】1.34.4 已不再声明该键，属无效遗留配置，建议删除 |
| `cmake.configureOnOpen` | `true` | 打开即配置，正确 |
| `cmake.showOptionsMovedNotification` | `false` | 屏蔽"选项已迁移"提示 |
| `qt-core.additionalQtPaths` | `[{ Qt-6.11.2-win32-g++-x86_64_from_PATH, C:\msys64\ucrt64\bin\qtpaths.EXE }]` | 指向 MSYS2 版 Qt 6.11.2 的 qtpaths |
| `workbench.editorAssociations` | `*.qrc → qt-core.qrcEditor`；`*.ui → default` | `.qrc` 走资源编辑器；`.ui` 默认文本模式打开 |
| `editor.bracketPairColorization.enabled` | `true` | 内置括号配色开 |
| `editor.guides.bracketPairs` | `true` | 括号导线开 |
| `workbench.colorCustomizations` | 6 组括号前景/导线色 + `unexpectedBracket: #B00020` | 细致的自定义配色 |
| `RainbowBrackets.consecutivePairColors` / `independentPairColors` | 6 色循环 + 异常色 `#B00020` | 第三方括号配色同时启用 |
| `RainbowBrackets.depreciation-notice` | `false` | 屏蔽了废弃提示 |
| `editor.defaultFormatter` | `"GitHub.copilot-chat"` | 【注意】指向未安装的扩展 |
| `editor.insertSpaces` | `false` | 全局用 Tab 缩进 |
| `editor.tabSize` | `2` | 全局缩进宽度 2 |
| `files.exclude` | 隐藏 `.git/.svn/*.olean/.classpath/...` | 与 C++ 无关但影响文件树；cpptools 另有独立的 `C_Cpp.files.exclude`（默认含 `**/.vscode`、`**/.vs`） |
| `files.autoSave` / `editor.formatOnSave` | **无** | 见 §2.7 |

### 3.2 工作区级（`D:\Courses\cpp\cpp-coding-2026-0\.vscode\settings.json`）

```jsonc
"cmake.sourceDirectory": "D:/Courses/cpp/cpp-coding-2026-0/0-intro/guess-number-qt",  // 硬编码绝对路径
"cmake.buildDirectory": "${workspaceFolder}/build",
"cmake.configureSettings": { "CMAKE_EXPORT_COMPILE_COMMANDS": "ON" },
"C_Cpp.default.configurationProvider": "ms-vscode.cmake-tools",   // 由 CMake 供给 IntelliSense
"C_Cpp.default.compilerPath": "C:/msys64/ucrt64/bin/g++.exe",
"C_Cpp.default.cppStandard": "c++20",
"C_Cpp.default.compileCommands": "${workspaceFolder}/build/compile_commands.json"
```

评价：这套配置**思路正确** —— 以 CMake 为唯一真值来源，把 `compile_commands.json` 交给 cpptools。三处可改进：
1. `cmake.sourceDirectory` 写成绝对盘符路径，换机器/重命名即失效，应改为 `${workspaceFolder}/0-intro/guess-number-qt`；
2. `cmake.configureSettings` 里的导出开关与 `cmake.exportCompileCommandsFile`（默认 `true`）重复；
3. 缺少 `[cpp]` 语言块（缩进、格式化器、inlay hints 的教学化设置）。

---

## 4. 推荐配置

### 4.1 用户级改动（最小集，建议立刻做）

```jsonc
{
  // 1) 删除失效的 C_Cpp.updateChannel

  // 2) 未安装 clangd → 关闭该语言服务器，避免与 cpptools 冲突
  "clangd.enable": false,

  // 3) 修复悬空的默认格式化器：按语言指定
  "[cpp]":   { "editor.defaultFormatter": "ms-vscode.cpptools" },
  "[c]":     { "editor.defaultFormatter": "ms-vscode.cpptools" },

  // 4) 教学向：打开类型/参数名内联提示
  "C_Cpp.inlayHints.autoDeclarationTypes.enabled": true,
  "C_Cpp.inlayHints.parameterNames.enabled": true,

  // 5) 保存时的规范动作
  "editor.formatOnSave": true,
  "files.trimTrailingWhitespace": true,
  "trailing-spaces.trimOnSave": true,

  // 6) 减少推广提示
  "cpp-devtools.suppressMscpplsPromotion": true,
  "qt-core.showWelcomePageOnActivation": false
}
```

> 【建议】不建议全局打开 `files.autoSave`：初学阶段"显式 Ctrl+S + 看编译报错"是有教学价值的动作节奏；若用于录屏演示，可临时设 `files.autoSave: "afterDelay"`。

### 4.2 工作区 `.vscode/settings.json`（建议版）

```jsonc
{
  "cmake.sourceDirectory": "${workspaceFolder}/0-intro/guess-number-qt",
  "cmake.buildDirectory": "${workspaceFolder}/build",
  "cmake.configureOnOpen": true,
  "cmake.exportCompileCommandsFile": true,
  "cmake.setBuildTargetSameAsLaunchTarget": true,
  "cmake.options.statusBarVisibility": "visible",

  "C_Cpp.default.configurationProvider": "ms-vscode.cmake-tools",
  "C_Cpp.default.compilerPath": "C:/msys64/ucrt64/bin/g++.exe",
  "C_Cpp.default.cppStandard": "c++20",
  "C_Cpp.default.cStandard": "c17",
  "C_Cpp.default.compileCommands": "${workspaceFolder}/build/compile_commands.json",
  "C_Cpp.default.intelliSenseMode": "windows-gcc-x64",

  // 教学专属：C/C++ 单独用 4 空格缩进，不动全局
  "[cpp]": {
    "editor.insertSpaces": true,
    "editor.tabSize": 4,
    "editor.detectIndentation": false,
    "editor.defaultFormatter": "ms-vscode.cpptools"
  },
  "[c]": {
    "editor.insertSpaces": true,
    "editor.tabSize": 4,
    "editor.detectIndentation": false
  },

  // 诊断呈现：把编译错误直接贴到代码行尾
  "errorLens.enabled": true,
  "errorLens.enabledDiagnosticLevels": ["error", "warning"],
  "errorLens.fontSize": "-3px",

  "files.eol": "\n"
}
```

### 4.3 `.vscode/tasks.json`（在现有基础上加固）

```jsonc
{
  "version": "2.0.0",
  "tasks": [
    {
      "type": "cppbuild",
      "label": "C/C++: g++.exe 生成活动文件",
      "command": "C:\\msys64\\ucrt64\\bin\\g++.exe",
      "args": [
        "-fdiagnostics-color=always",
        "-finput-charset=UTF-8",
        "-fexec-charset=UTF-8",
        "-Wall", "-Wextra",
        "-g",
        "-std=c++20",
        "${file}",
        "-o",
        "${fileDirname}\\${fileBasenameNoExtension}.exe"
      ],
      "options": { "cwd": "${fileDirname}" },
      "problemMatcher": ["$gcc"],
      "group": { "kind": "build", "isDefault": true },
      "detail": "编译器: C:\\msys64\\ucrt64\\bin\\g++.exe"
    }
  ]
}
```

> `-fexec-charset=UTF-8` 解决 Windows 控制台中文输出乱码；`-Wall -Wextra` 是教学必需。

### 4.4 `.vscode/launch.json`（gdb 调试）

```jsonc
{
  "version": "0.2.0",
  "configurations": [
    {
      "name": "(gdb) 启动",
      "type": "cppdbg",
      "request": "launch",
      "program": "${fileDirname}\\${fileBasenameNoExtension}.exe",
      "args": [],
      "stopAtEntry": false,
      "cwd": "${fileDirname}",
      "environment": [],
      "externalConsole": false,
      "MIMode": "gdb",
      "miDebuggerPath": "C:\\msys64\\ucrt64\\bin\\gdb.exe",
      "setupCommands": [
        { "description": "为 gdb 启用整齐打印", "text": "-enable-pretty-printing", "ignoreFailures": true }
      ],
      "preLaunchTask": "C/C++: g++.exe 生成活动文件"
    }
  ]
}
```

> CMake 项目不需要手写 `program`/`preLaunchTask`：用 CMake Tools 状态栏的 ▶ 即可，它会由 `cmake.debugConfig` 生成调试配置。

### 4.5 `.clang-format`（放在课程仓库根目录）

```yaml
---
Language:        Cpp
BasedOnStyle:    Google
Standard:        c++20
IndentWidth:     4
TabWidth:        4
UseTab:          Never
ColumnLimit:     100
PointerAlignment: Left
DerivePointerAlignment: false
AllowShortFunctionsOnASingleLine: Inline
SortIncludes:    true
```

配合 `"C_Cpp.clang_format_style": "file"`（默认即是），学生 clone 仓库后不改任何设置也能得到一致风格。

---

## 5. 待办与排障清单

### 5.1 补齐缺失的二进制（MSYS2 UCRT64）

```bash
# clangd / clang-tidy / clang-format（三件套，约数百 MB）
pacman -S mingw-w64-ucrt-x86_64-clang-tools-extra

# make（Makefile Tools 必需；注意装出来的可执行文件名是 mingw32-make）
pacman -S mingw-w64-ucrt-x86_64-make
pacman -S mingw-w64-ucrt-x86_64-toolchain   # 想一次补全整个工具链组时用这个
```

> 安装后请务必用 `pacman -Q <pkg>` 复核是否真的装上（`pacman -S` 弹出的组/成员菜单在光标确认前什么都没装）。若走上述三件套路线，Makefile Tools 需把 `makefile.makePath` 显式写成 `C:/msys64/ucrt64/bin/mingw32-make.exe`。

### 5.2 排障速查

| 症状 | 首先检查 |
|---|---|
| `#include <iostream>` 报找不到 | `C_Cpp.default.compilerPath` 是否指向真实 g++；有无 `compile_commands.json` |
| 有重复的两份红色波浪线 | cpptools 与 clangd 是否同时启用（`clangd.enable`） |
| `Format Document` 提示无格式化器 | `editor.defaultFormatter` 是否指向已安装扩展 |
| Qt 类成员在调试器里显示为内存地址 | `qttools.injectNatvisFile` 是否为 `true` 且 natvis 已注入 `launch.json` |
| Makefile 项目无反应 | 是否安装了 make；`makefile.makePath` 是否与实际文件名一致 |
| 中文输出乱码 | 编译参数加 `-fexec-charset=UTF-8`；或调 `cmake.outputLogEncoding` |
| 括号着色异常 / 行尾消息错位 | Rainbow Brackets 装饰与 Error Lens 装饰冲突，按 §2.6 二选一 |

### 5.3 建议禁用的冗余项

- `tal7aouy.rainbow-bracket`（已被内建取代且自称废弃）
- `ionutvmi.path-autocomplete` 与 `christian-kohler.path-intellisense` 保留其一
- `ms-vscode.makefile-tools`（课程若不用 Makefile）
- `llvm-vs-code-extensions.vscode-clangd`（本机无 clangd，且会与 cpptools 冲突）

---

## 附录 A：配置文件与路径速查

| 用途 | 路径 |
|---|---|
| 用户设置 | `%APPDATA%\Code\User\settings.json` |
| 插件目录 | `%USERPROFILE%\.vscode\extensions` |
| 键绑定 | 本机不存在 `keybindings.json`【实测】 |
| cpptools 项目配置 | `<workspace>\.vscode\c_cpp_properties.json`（本机未创建，配置写在 settings.json 的 `C_Cpp.default.*` 里） |
| 构建任务 | `<workspace>\.vscode\tasks.json` |
| 调试配置 | `<workspace>\.vscode\launch.json`（本机未创建，调试依赖 CMake Tools 自动生成） |
| 代码风格 | 仓库根 `.clang-format`（本机未创建） |

## 附录 B：配置项前缀索引

| 前缀 | 插件 | 项数 |
|---|---|---|
| `C_Cpp.*` | cpptools | 164 |
| `cmake.*` | CMake Tools | 104 |
| `errorLens.*` | Error Lens | 76 |
| `remote.SSH.*` | Remote - SSH | 35 |
| `makefile.*` | Makefile Tools | 31 |
| `clangd.*` | clangd | 17 |
| `RainbowBrackets.*` | Rainbow Brackets | 17 |
| `qt-qml.*` | Qt Qml | 14 |
| `path-autocomplete.*` | Path Autocomplete | 13 |
| `trailing-spaces.*` | Trailing Spaces | 12 |
| `path-intellisense.*` | Path Intellisense | 9 |
| `qt-core.*` | Qt Core | 8 |
| `remote.WSL.*` | Remote - WSL | 8 |
| `qttools.*` | Qt tools | 7 |
| `cpp-devtools.*` | C/C++ DevTools | 4 |
| `qt-cpp.*` | Qt C++ | 4 |
| `qt-ui.*` | Qt UI | 1 |
| `vim.*` | Vim（通用编辑，非 C++ 专属） | 111 |

---

## 安全提醒（与本文档无关但必须告知）

扫描过程中发现用户级 `settings.json` 内含一处**明文 API Key**：

```
"chatgpt.apiKey": "sk-...（已在此文档中隐去）"
```

它以明文形式存储在本机 JSON 中，且该处属于任何可读用户目录的进程/同步的可见范围。若 VS Code Settings Sync 处于开启状态（本机 `sync.autoUpload: true`【实测】），该值还可能已被上传至云端账户。建议尽快到对应服务商吊销/轮换该密钥，并改为环境变量或密钥管理器注入。本文档未记录该密钥的任何内容。

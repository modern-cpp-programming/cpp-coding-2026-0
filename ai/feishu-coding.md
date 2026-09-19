# 飞书文档与代码仓库协作 Prompt

本文档记录了将飞书讲义文档与本地 C++ 代码仓库关联的三个子任务及一个组合任务的标准化 prompt。

## 通用约定

- 代码仓库根目录：`D:\Courses\cpp\cpp-coding-2026-0`
- 编译标准：C++20（`g++ -std=c++20 -Wall -Wextra`）
- 飞书文档读取：使用 `lark-cli docs +fetch --doc "<URL>" --doc-format markdown --as user`
- 每个任务完成后均执行 `git add` → `git commit -m "<message>"` → `git push`
- 提交信息风格：动词开头，简洁描述本次变更

### 前置确认（强制）

在执行任何子任务之前，必须先检查该任务所需的输入是否齐全：

- 任务一/二/四需要：**飞书文档 URL**、**仓库子目录路径**；
- 任务三需要：**仓库子目录路径**。

若任一必需输入缺失或含糊不清，**必须先以提问方式向用户确认**，待用户逐一明确后再开始执行；不得自行猜测 URL、目录名或其他关键参数，也不得基于上下文推测后直接动手。提问应一次性列出所有待确认项，避免来回追问。

---

## 任务一：feishu-coding-list（飞书文档代码列表）

### 输入

- 飞书讲义文档 URL（必需）
- 代码仓库子目录路径（必需，如 `1-types-io`、`2-if-for-array`）

### 执行步骤

1. 使用 `lark-cli docs +fetch` 读取指定飞书文档全文（`--doc-format markdown`）。
2. 从文档中提取所有完整可运行的 C++ 源代码文件，识别方式：
   - 代码块标注为 `cpp` 或 `c++`；
   - 代码块首行包含 `// File: <filename>.cpp` 标记。
3. 按代码块在文档中出现的先后顺序排列。
4. 在指定子目录下（若不存在则创建）的 `README.md` 中，追加或新建以下表格：

   | 顺序 | 文件名 | 简介 | 飞书链接 |
   |------|--------|------|----------|
   | 1 | `circle.cpp` | 计算圆的周长与面积，演示 `std::cout` 与 `fixed`/`setprecision` | [circle.cpp](https://njusecourse.feishu.cn/wiki/xxx#block-anchor) |

   - **简介**：从代码块上方的引用块（`>` 开头）或紧邻标题中提取一句话描述。
   - **飞书链接**：指向该代码块在飞书文档中的位置。使用 `--detail with-ids` 重新读取以获取 block ID，拼成 `<文档URL>#<block_id>` 形式。
5. 若子目录下已有 `README.md`，在其末尾追加表格，不覆盖已有内容。
6. `git add` 该 `README.md`，提交并推送。

### 输出

- 指定子目录下的 `README.md` 中新增/更新了代码列表表格。

---

## 任务二：feishu-coding-sync（飞书讲义与代码仓库同步）

### 输入

- 飞书讲义文档 URL（必需），包含代码示例与预期输出。
- 代码仓库子目录路径（必需）。

### 执行步骤

1. 使用 `lark-cli docs +fetch` 读取飞书文档全文。
2. 按任务一提取的代码列表顺序，将每个 `.cpp` 源代码文件原样写入指定子目录：
   - 文件名与 `// File:` 注释中的名称一致；
   - 代码内容逐字复制，不做"改进"或风格调整。
3. 对每个 `.cpp` 文件执行编译：

   ```powershell
   g++ -std=c++20 -Wall -Wextra -o <name>.exe <name>.cpp
   ```

   - 编译错误须修复（通常是缺少 `#include` 或链接数学库 `-lm`）。
   - 警告（如未使用变量、未初始化变量）若是讲义故意演示的 UB 示例，保留原样。
4. 运行每个可执行文件，捕获标准输出：
   - 无输入的程序直接运行；
   - 需要交互输入的程序，从文档中给出的示例输入构造管道数据，用 `Get-Content input.txt | .\program.exe` 或内联字符串管道喂入。
5. 将实际输出与飞书文档中该代码块下方标注的预期输出（通常在 ```text 或 ```bash 代码块中）逐字符对比：
   - 注意尾部换行、制表符（`\t`）、空格数量、浮点数精度。
   - 若有差异，检查代码是否与文档逐字一致；若代码一致但输出不同，记录差异并标注（如平台/编译器差异），不强行修改代码。
6. 对未定义行为（UB）演示类程序（如读取未初始化变量），输出不可预测属正常现象，记录即可。
7. 所有可确定性验证的程序输出一致后，`git add` 全部新增 `.cpp` 文件，提交并推送。

### 输出

- 指定子目录下生成了所有 `.cpp` 源文件。
- 每个程序的运行输出已与讲义预期输出核对。

---

## 任务三：coding2pdf（代码仓库源文件转 PDF）

### 输入

- 代码仓库子目录路径（必需，如 `1-types-io`）。

### 执行步骤

1. 读取该子目录下的 `README.md`，提取其中「代码列表」表格的顺序与文件名。
2. 在该子目录下创建 `pdf/` 子目录（若不存在）。
3. 对每个 `.cpp` 文件生成单独的 PDF：
   - 使用 pandoc + xelatex 管线：
     ```powershell
     pandoc <file>.cpp -o pdf/<file>.pdf `
       --syntax-highlighting=tango `
       -V geometry:margin=1in `
       -V fontsize=11pt `
       --pdf-engine=xelatex `
       -V CJKmainfont="Microsoft YaHei"
     ```
   - 中文注释文件必须用 `xelatex`（`pdflatex` 不支持 Unicode 中文）。
   - 生成前将源码包装在带标题的 Markdown 代码块中（标题为文件名）。
4. 按 README 表格中的顺序，使用 `pdfunite` 将所有单独 PDF 合并为一个 PDF，命名为 `<子目录名>.pdf`（如 `1-types-io.pdf`），保存到 `pdf/` 目录。
5. 验证：单独 PDF 数量与 README 表格行数一致；合并 PDF 文件大小合理。
6. `git add pdf/` 目录，提交并推送。

### 输出

- `<子目录>/pdf/` 下包含每个源文件的单独 PDF 和一个合并 PDF。

---

## 任务四：feishu-coding（飞书文档与代码仓库全流程）

### 输入

- 飞书讲义文档 URL（必需）。
- 代码仓库子目录路径（必需）。

### 执行步骤

按顺序依次执行：

1. **任务一** `feishu-coding-list`：读取飞书文档，在子目录 README.md 中生成代码列表表格。
2. **任务二** `feishu-coding-sync`：根据代码示例生成 `.cpp` 文件，编译运行测试并与预期输出对比。
3. **任务三** `coding2pdf`：将 `.cpp` 文件导出为单独 PDF 并按 README 顺序合并。

每步完成后提交推送，最终在 README.md 中补充 PDF 文件清单。

### 输出

- 子目录下包含：所有 `.cpp` 源文件、含代码列表的 `README.md`、`pdf/` 目录（单独 PDF + 合并 PDF）。
- 全部变更已推送到远程仓库。

# 8-pointer

第 8 讲：指针（pointer）。以课堂上的七句话为主线：前四句借助 `pointer.cpp` 讲清变量三要素、左值/右值、指针与解引用，后三句讲清数组名退化、指针算术与"数组名不是变量"；再以选择排序为统一案例，从栈上数组演进到 `new[]`/`delete[]` 与手动管理的代价。本讲只建立"裸指针借用、句柄拥有"的问题意识；`unique_ptr`、`shared_ptr` 与生命周期契约已迁至《11-smart-pointer》。全部示例为 C++20 代码。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `pointer.cpp` | 2.1–2.4 节：七句话的前四句，变量三要素、左值/右值、取址与解引用、改绑与经指针写入、二级指针 `int**` | [pointer](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnN3tbrQFZpixCNQ3aq0blDd) |
| 2 | `swap-pointer.cpp` | 2.6 节：按值传参交换失败与指针参数交换成功的对照 | [swap-pointer](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnPBezDnMtdugfaCMvL1PcNf) |
| 3 | `rational-this.cpp` | 2.7 节：`this` 是指向当前对象的隐式指针，`return *this` 支持链式调用 | [rational-this](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnRPDITODaA9KafWJJvoomsg) |
| 4 | `arrow-overload.cpp` | 2.7.3 节：只重载 `operator->` 时 `p->m` 可编译而 `(*p).m` 编译失败，印证"语法糖"说法的边界 | [arrow-overload](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcn3RMbcTzwenu1evZPfWD2rc) |
| 5 | `pointer-array.cpp` | 3.1–3.3 节：数组名退化、`arr[i]` 与 `*(arr + i)` 等价、指针相减、数组名不可改绑的两个编译错误 | [pointer-array](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnPxwUvgO8VqevExasGVif5c) |
| 6 | `selection-sort.cpp` | 3.4 节：数组形参即指针，选择排序全程用地址运算定位槽位，`const int*` 表达只读 | [selection-sort](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnBuuDFjXUB0ljAvlt67qHDd) |
| 7 | `pointer-const.cpp` | 3.5 节：`const` 与 `*` 的四种组合，保留三个真实编译错误注释 | [pointer-const](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnj1MunZ9jE9fGk1C6x9MV5f) |
| 8 | `selection-sort-new.cpp` | 4.2 节：运行时读入长度，`new int[len]` 与 `delete[]` 配对管理自由存储区数组 | [selection-sort-new](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcnSPa6KKTSImcfUzXo5EhP5b) |
| 9 | `selection-sort-leak.cpp` | 4.3 节（WRONG）：提前 `return 1` 跳过 `delete[]` 造成内存泄漏 | [selection-sort-leak](https://njusecourse.feishu.cn/wiki/BvRSw7ZinigWeGkMbLFcnsADnGd#doxcngAizIruPlTVMi599VQwbvR) |

## 编译与运行

统一使用讲义中的严格警告选项（MinGW-w64 UCRT 的 GCC 16.2.0，默认 C++20）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic your_file.cpp -o your_file
./your_file
```

需要读入长度的三个选择排序版本运行时按提示输入整数人数，例如输入 `5`；调试动态内存问题时可另加 sanitizer：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -fsanitize=address,undefined your_file.cpp -o your_file
```

## 输出核对

9 个源文件均在 GCC 16.2.0、`-std=c++20 -Wall -Wextra -Wpedantic` 下编译通过，运行输出与讲义"预期输出"一致；WRONG 程序的现象以讲义说明为准：

- `selection-sort-leak.cpp`：编译期零警告；输入 `120` 时打印 `too many students` 并以状态码 1 退出，泄漏本身没有任何运行时提示。
- `pointer.cpp` 中的地址值随运行环境变化，讲义已说明其含义而非固定数值。

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`-V CJKmainfont="Microsoft YaHei"`），并合并为 `pdf/8-pointer.pdf`。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/pointer.pdf` | `pdf/8-pointer.pdf` |
| 2 | `pdf/swap-pointer.pdf` | `pdf/8-pointer.pdf` |
| 3 | `pdf/rational-this.pdf` | `pdf/8-pointer.pdf` |
| 4 | `pdf/arrow-overload.pdf` | `pdf/8-pointer.pdf` |
| 5 | `pdf/pointer-array.pdf` | `pdf/8-pointer.pdf` |
| 6 | `pdf/selection-sort.pdf` | `pdf/8-pointer.pdf` |
| 7 | `pdf/pointer-const.pdf` | `pdf/8-pointer.pdf` |
| 8 | `pdf/selection-sort-new.pdf` | `pdf/8-pointer.pdf` |
| 9 | `pdf/selection-sort-leak.pdf` | `pdf/8-pointer.pdf` |

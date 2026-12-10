# 10-vector

第 10 讲：容器（container）。先用 `std::vector` 的用法地图定下外部形状，再从 `int` 元素的起点版 `MiniVector` 出发，沿“加容量与翻倍扩容 → `push_back` 的复制／移动重载与 `emplace_back` → 指针当迭代器 → 类模板化 → `.cpp` 与 `.h` 的组织”逐版本演进，第 8 章把教学实现与标准库逐项对照，第 9 章用 `std::span` 讲“不拥有存储的一段元素”。全部示例为 C++20 代码。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `std-vector-tour.cpp` | 2.1 节：`std::vector` 的用法地图——插入、`reserve`、下标、复制、移动与 `end() - begin()`，每条用法都能对应到本讲后面的一章 | [std-vector-tour](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnexwioMskTFJ95CKmKx0Rjc) |
| 2 | `mini-vector-basic.h` | 2.2 节：`int` 元素的起点版 `MiniVector`，五个特殊成员齐备，`push_back` 每次只多申请一个位置，还没有 `capacity` | [mini-vector-basic.h](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnm14LkWsnNzBglBk9Ju4UPA) |
| 3 | `mini-vector-basic.cpp` | 2.2 节：复制、移动与析构的可观察行为——改副本不影响原对象，移动后源对象 `empty()` 为真 | [mini-vector-basic.cpp](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnfc4V3fTPDQ1JCxIRb6OXog) |
| 4 | `mini-vector-capacity.h` | 3.3 节：引入 `capacity_`、`reserve` 与翻倍扩容；`allocate` 与 `construct_at` 分开，迁移用 `move_if_noexcept` | [mini-vector-capacity.h](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnjPNTVQMsVhg6VS2Yy3OHDd) |
| 5 | `mini-vector-capacity.cpp` | 3.3 节：连续插入 5 个元素打印容量序列 1、2、4、4、8，并记录扩容前后首元素地址已经改变 | [mini-vector-capacity.cpp](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcn88oOvRZA89Jhf9pOgAIRme) |
| 6 | `noexcept-move.cpp` | 3.5 节：`move_if_noexcept` 的实测——移动构造标 `noexcept(false)` 的类扩容时被复制，标 `noexcept` 的被移动 | [noexcept-move](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnIS8mECsbmLGGXsTjAgF9De) |
| 7 | `std-vector-push-emplace.cpp` | 4.1 节：`std::vector<std::string>` 上的三条插入路径——复制、移动与 `emplace_back` 原地构造 | [std-vector-push-emplace](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnMZdV4t9tdWdl2coChAd0Ee) |
| 8 | `mini-vector-push-emplace.h` | 4.2–4.3 节：容量版加上 `push_back(const int&)`、`push_back(int&&)` 与 `emplace_back`；讲义以两段节选给出，此处按节选拼进上一版头文件 | [mini-vector-push-emplace.h](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnclMzDeGH9CjYj0ItgGK0Eh) |
| 9 | `mini-vector-push-emplace.cpp` | 4.5 节：五种插入方式各用一次，`emplace_back(30)` 返回的引用被改成 31，`int` 被移动后仍是原值 | [mini-vector-push-emplace.cpp](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcn8GCjcjjBmmqYoOIQwksrDf) |
| 10 | `mini-vector-iterator.h` | 5.2–5.3 节：补上四个迭代器成员类型与 `begin`／`end`／`rbegin`／`rend` 四对重载；同样由节选拼成完整头文件 | [mini-vector-iterator.h](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnTUkcnAfXm6tb2wRWxx1hMb) |
| 11 | `mini-vector-iterator.cpp` | 5.5 节：指针即迭代器——`static_assert` 校验成员类型，`sort`、反向遍历与 `find`／`distance` 直接可用 | [mini-vector-iterator.cpp](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnohDqAnxUJ5Yqy47kU3OHrn) |
| 12 | `mini-vector.h` | 6.1 节：最终版类模板 `MiniVector<T>`，十一个成员类型、两个 `push_back`、`emplace_back` 与迭代器全家族 | [mini-vector.h](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcne0Yb5VTffsVQka4ojB4QUb) |
| 13 | `mini-vector-template.cpp` | 6.5 节：`MiniVector<std::string>` 重现复制／移动的差别，`reserve(1)` 之后两次扩容，容量序列 1、2、4 | [mini-vector-template](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnuzRAd7Nf4yTCyeIx9uT6le) |
| 14 | `rational.h` | 第 7 讲 `Rational` 的头文件形式，为 7.2–7.5 的多文件示例提供元素类型（讲义正文按第 7 讲约定引用，未单独给出代码块） | [7.4 用 Rational 作元素](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnnXhjwKqkCI31r88PF1a1ch) |
| 15 | `rational-print.h` | 7.2 节：非模板函数只留声明，用前置声明 `class Rational;` 而不是包含 `rational.h` | [rational-print.h](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcn8znAvGTmuDbgoCGlopAPch) |
| 16 | `rational-print.cpp` | 7.2 节：`print_rational` 的定义放进 `.cpp`，函数体要调用 `num()` 与 `den()` 才需要完整类型 | [rational-print.cpp](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnb6e0KpgljvcL4uzBRvu17g) |
| 17 | `rational-demo.cpp` | 7.2 节：两个翻译单元由链接器会合，`MiniVector<Rational>` 的三个元素打印 `1/2`、`1/3`、`3/4` | [rational-demo](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnpLpiK9BTPiQDvtN5iezksh) |
| 18 | `mini-vector-decl.h` | 7.3 节：只有声明、没有定义的模板头文件，故意让使用它的翻译单元拿不到模板定义 | [mini-vector-decl.h](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcndQm2nfltgcCkF87jmEDbHd) |
| 19 | `mini-vector-def.cpp` | 7.3 节：模板定义放在 `.cpp` 里，编译无错，链接阶段才暴露 `undefined reference` | [mini-vector-def.cpp](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcntSLjC9YmeEPcCYxkl5Z75e) |
| 20 | `rational-link-error.cpp` | 7.3 节：只包含声明头文件的使用方，与 `mini-vector-def.cpp` 链接必然失败；本讲只做编译与链接检查 | [rational-link-error](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnBIQlLOtkSpuNcoVGApJbW9) |
| 21 | `mini-vector-extern.h` | 7.5 节：`extern template class MiniVector<Rational>;` 告诉本翻译单元不要再隐式实例化 | [mini-vector-extern.h](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnKl4rY77NO7hCDTMdUuV8Qf) |
| 22 | `mini-vector-explicit.cpp` | 7.5 节：`template class MiniVector<Rational>;` 在一处强制生成全部成员函数的代码 | [mini-vector-explicit](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcneHPvLCLLvrj076DF72jp4d) |
| 23 | `explicit-main.cpp` | 7.5 节：只包含带 `extern template` 的头文件，链接时从 `mini-vector-explicit.o` 取符号，输出 `size = 1` | [explicit-main](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnMIG061C7AlMcAg7uGaUHeh) |
| 24 | `span-demo.cpp` | 9.2 节：`std::span<const int>` 同时携带首地址与长度，`std::vector`、内置数组与子范围三种来源共用一个形参 | [span-demo](https://njusecourse.feishu.cn/wiki/GJJvwJI1tihNRckvJGYcxlThnYb#doxcnpGXNjUO6SyGS89pvEaEOrd) |

第 3.2 节只给出 `mini-vector-reserve.h` 里 `reserve` 与 `push_back` 两个函数的片段，正文说明“其余成员与第 2 章结构相同”，没有可独立编译的完整版本，因此不单独成文件；该节的行为由第 4 个文件 `mini-vector-capacity.h` 与第 5 个文件逐字复现。第 11 章授课计划里提到的 `mini-vector-reserve.cpp` 同理。

## 编译与运行

统一使用讲义中的严格警告选项（MinGW-w64 UCRT 的 GCC 16.2.0，默认 C++20）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow your_file.cpp -o your_file
./your_file
```

需要多个翻译单元或只做编译检查的文件：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow rational-demo.cpp rational-print.cpp -o rational-demo
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow explicit-main.cpp mini-vector-explicit.cpp -o explicit-main
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -c rational-print.cpp -o rational-print.o
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -c mini-vector-def.cpp -o mini-vector-def.o
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow rational-link-error.cpp mini-vector-def.cpp -o rational-link-error
```

最后一条按讲义预期失败：`rational-link-error.cpp` 只看得到 `mini-vector-decl.h` 的声明，`mini-vector-def.cpp` 没有被要求实例化任何特化，链接器找不到符号。本机实测输出与 7.3 节的“链接错误（原文）”逐字一致，四条 `undefined reference` 的偏移分别是 `.text+0x4b`、`.text+0x70`、`.text+0x94`、`.text+0xaa`：

```text
rational-link-error.cpp:(.text+0x4b): undefined reference to `MiniVector<Rational>::push_back(Rational const&)'
rational-link-error.cpp:(.text+0x70): undefined reference to `MiniVector<Rational>::size() const'
rational-link-error.cpp:(.text+0x94): undefined reference to `MiniVector<Rational>::~MiniVector()'
rational-link-error.cpp:(.text+0xaa): undefined reference to `MiniVector<Rational>::~MiniVector()'
collect2.exe: error: ld returned 1 exit status
```

## 输出核对

11 个可运行程序均以 `g++ -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow` 编译，零警告；运行输出与讲义“预期输出”逐字一致，包括行尾那个空格（`10 20 30 ` 这类由 `std::cout << value << ' '` 产生的尾随空格）。几点需要说明：

- `rational-print.cpp`、`mini-vector-def.cpp`、`mini-vector-explicit.cpp` 没有 `main`，只做 `-c` 编译检查，零警告。
- `rational-link-error.cpp` 只参与“编译通过、链接失败”的检查，不进入运行路径，与 7.3 节的说明一致。
- 第 3.2 节的 `mini-vector-reserve.h` 与第 11 章提到的 `mini-vector-reserve.cpp` 在讲义中没有完整文件，未纳入本目录；它们的容量序列由 `mini-vector-capacity.cpp` 的输出现成对照（正文称两版输出逐字相同）。
- 第 4、5 章的头文件在讲义中以节选形式给出，本目录的 `mini-vector-push-emplace.h`、`mini-vector-iterator.h` 是把节选逐字放进上一版头文件得到的完整版本，插入位置与 `mini-vector.h` 的成员顺序一致，节选中的每一行都未改动。

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`-V CJKmainfont="Microsoft YaHei"`），并合并为 `pdf/10-vector.pdf`；导出脚本见 `export_pdf.py`。头文件的单独 PDF 以 `-h` 结尾，与同名 `.cpp` 区分。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/std-vector-tour.pdf` | `pdf/10-vector.pdf` |
| 2 | `pdf/mini-vector-basic-h.pdf` | `pdf/10-vector.pdf` |
| 3 | `pdf/mini-vector-basic.pdf` | `pdf/10-vector.pdf` |
| 4 | `pdf/mini-vector-capacity-h.pdf` | `pdf/10-vector.pdf` |
| 5 | `pdf/mini-vector-capacity.pdf` | `pdf/10-vector.pdf` |
| 6 | `pdf/noexcept-move.pdf` | `pdf/10-vector.pdf` |
| 7 | `pdf/std-vector-push-emplace.pdf` | `pdf/10-vector.pdf` |
| 8 | `pdf/mini-vector-push-emplace-h.pdf` | `pdf/10-vector.pdf` |
| 9 | `pdf/mini-vector-push-emplace.pdf` | `pdf/10-vector.pdf` |
| 10 | `pdf/mini-vector-iterator-h.pdf` | `pdf/10-vector.pdf` |
| 11 | `pdf/mini-vector-iterator.pdf` | `pdf/10-vector.pdf` |
| 12 | `pdf/mini-vector-h.pdf` | `pdf/10-vector.pdf` |
| 13 | `pdf/mini-vector-template.pdf` | `pdf/10-vector.pdf` |
| 14 | `pdf/rational-h.pdf` | `pdf/10-vector.pdf` |
| 15 | `pdf/rational-print-h.pdf` | `pdf/10-vector.pdf` |
| 16 | `pdf/rational-print.pdf` | `pdf/10-vector.pdf` |
| 17 | `pdf/rational-demo.pdf` | `pdf/10-vector.pdf` |
| 18 | `pdf/mini-vector-decl-h.pdf` | `pdf/10-vector.pdf` |
| 19 | `pdf/mini-vector-def.pdf` | `pdf/10-vector.pdf` |
| 20 | `pdf/rational-link-error.pdf` | `pdf/10-vector.pdf` |
| 21 | `pdf/mini-vector-extern-h.pdf` | `pdf/10-vector.pdf` |
| 22 | `pdf/mini-vector-explicit.pdf` | `pdf/10-vector.pdf` |
| 23 | `pdf/explicit-main.pdf` | `pdf/10-vector.pdf` |
| 24 | `pdf/span-demo.pdf` | `pdf/10-vector.pdf` |

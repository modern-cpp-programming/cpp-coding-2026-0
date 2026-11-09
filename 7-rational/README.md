# 7-rational

第 7 讲：类与对象（class & object）。以 `Rational` 为唯一案例连续十余次重构：从两个 `int`、`struct` 出发，依次引入封装、构造函数与成员初始化列表、对象不变量、const 成员函数、运算符重载、值语义与特殊成员函数，最终组合成可独立编译的 `mini-rational.cpp`。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `two-ints.cpp` | 2.1 节：只用四个 `int` 加两个输出参数相加有理数，暴露“数据语义未在类型层面表达”的两个问题 | [two-ints](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcnMB7u99Iy65KvjiBALLTmtd) |
| 2 | `rational-struct.cpp` | 2.2 节：用 `struct` 把 `num`/`den` 组织成 `Rational`，`add` 以聚合初始化返回新对象 | [rational-struct](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcnW9qzdMVQOl2CUpDziqdAac) |
| 3 | `mutate-struct.cpp` | 2.3 节：调用者可直接改写表示——原地乘 2 后得到未约分的 `2/4`，再把 `den` 置 0 造出 `2/0` | [mutate-struct](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcnSHjc7Q61eZzreOykcVANkg) |
| 4 | `rational-encap.cpp` | 3.2 节：重构为 `class`，表示私有、观察接口 `const`，`r.num_ = 1` 被编译器拒绝；同时演示无构造函数时的默认初始化 UB | [rational-encap](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcntz0q4r2SJpVcifQjB12tUd) |
| 5 | `rational-cons.cpp` | 4.2 节：增加默认与带参构造函数，用成员初始化列表建立并维护不变量（拒绝零分母、分母取正、`std::gcd` 约分） | [rational-cons](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcn1qm4My4aUQVCeuAM9RXMTf) |
| 6 | `value-init.cpp` | 4.3.3 节：对比默认初始化与值初始化——无用户构造函数时 `{}` 先清零得 `0/0`，有构造函数时得 `0/1` | [value-init](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcnfxeTALqBiAM5JHcZ5KsMue) |
| 7 | `nsdmi.cpp` | 4.4.3 节：用默认成员初始化器 `int num_{0};`、`int den_{1};` 把与参数无关的默认值写进声明处 | [nsdmi](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcn75TLhitH2cnwThp8Q4Kbfe) |
| 8 | `body-assign.cpp` | 4.4.5 节：构造函数体内赋值是赋值而非初始化——先默认构造出 `0/1`，再由 `r = Rational{3, 6}` 覆盖为 `1/2` | [body-assign](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcnIG4mMrig4HvYkejilObh0f) |
| 9 | `member-order.cpp` | 4.5 节：成员按声明顺序而非初始化列表顺序初始化，`den_{num_ + 1}` 读到未初始化的 `num_`，GCC 报 `-Wreorder` | [member-order](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcngpRYDqwdoy707HT1Nh8owf) |
| 10 | `mini-rational.cpp` | 第 9 章：完整可独立编译的 C++20 教学版，组合 `+=`/`+`/`*=`/`*`、`operator<<`、`= default` 比较与 `std::vector` 值语义，并以 `assert` 自验证 | [mini-rational](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcnc2B6eqYu87Ae6Lz4OuW5sb) |
| 11 | `accumulator.cpp` | 第 10 章：`RationalAccumulator` 以 `Rational sum_{}` 组合并委托 `+=`，演示 composition 与 delegation | [accumulator](https://njusecourse.feishu.cn/wiki/PyLiwUZZAi1Go2k49urcAIJ7nDc#doxcnJgDKDsSBYKdxsG5YLEFVmh) |

## 编译与运行

```bash
g++ -std=c++20 -Wall -Wextra -o mini-rational mini-rational.cpp
./mini-rational
```

`mini-rational.cpp` 在讲义中另给出更严格的一组警告选项（GCC 16.2.0 实测无警告）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow mini-rational.cpp -o mini-rational
```

## 输出核对

11 个源文件均以 `g++ -std=c++20 -Wall -Wextra` 编译通过，运行输出与讲义“预期输出”逐字一致；两处例外已在讲义中说明：

- `rational-encap.cpp`：`Rational r;` 默认初始化后读取未初始化成员，输出为不可预测的垃圾值（讲义只展示 `-Wmaybe-uninitialized` 警告）。
- `member-order.cpp`：编译期出现 `-Wreorder` 警告，运行输出 `0/1` 与讲义一致。

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`-V CJKmainfont="Microsoft YaHei"`），并合并为 `pdf/7-rational.pdf`。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/two-ints.pdf` | `pdf/7-rational.pdf` |
| 2 | `pdf/rational-struct.pdf` | `pdf/7-rational.pdf` |
| 3 | `pdf/mutate-struct.pdf` | `pdf/7-rational.pdf` |
| 4 | `pdf/rational-encap.pdf` | `pdf/7-rational.pdf` |
| 5 | `pdf/rational-cons.pdf` | `pdf/7-rational.pdf` |
| 6 | `pdf/value-init.pdf` | `pdf/7-rational.pdf` |
| 7 | `pdf/nsdmi.pdf` | `pdf/7-rational.pdf` |
| 8 | `pdf/body-assign.pdf` | `pdf/7-rational.pdf` |
| 9 | `pdf/member-order.pdf` | `pdf/7-rational.pdf` |
| 10 | `pdf/mini-rational.pdf` | `pdf/7-rational.pdf` |
| 11 | `pdf/accumulator.pdf` | `pdf/7-rational.pdf` |

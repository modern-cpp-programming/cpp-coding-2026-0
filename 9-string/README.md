# 9-string

第 9 讲：字符串与资源管理（string & resource ownership）。先观察标准库 `std::string` 的值语义，再手写教学版 `TinyString`，沿“动态存储 → 析构函数与 RAII → 深拷贝 → 复制赋值 → 移动语义”逐步暴露并修复资源泄漏、浅拷贝、自赋值与异常安全、不必要深拷贝；第 8 章用三组“只有复制 / 加上移动”的同构例子，把每一处搬运的调用记录摆出来；随后把 `std::string` 的运算符接口收在第 11 章（`[]` 与 `at`、`=`、`+=` 与 `+`、流、`<=>`、`""s`），最后回到 Rule of Three / Five / Zero，并以 `std::string_view` 对照“拥有者”与“视图”。全部示例为 C++20 代码。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `string-value-semantics.cpp` | 2.1 节：`std::string` 的值语义——修改副本首字符后原对象保持不变 | [string-value-semantics](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnRP0MZiWZHDrHbUON0eCfje) |
| 2 | `tiny-string-alloc.cpp` | 3.1 节：用 `char* data_` 与 `std::size_t size_` 持有 `new[]` 分配的字符数组，`c_str()`/`size()` 只读观察；尚无释放（3.3 节的泄漏来源） | [tiny-string-alloc](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJsYsv2j65162op8XzAQuOg) |
| 3 | `tiny-string-dtor.cpp` | 4.1 节：补上 `~TinyString()` 用 `delete[]` 与 `new[]` 配对，对象离开作用域即自动释放（RAII） | [tiny-string-dtor](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnalAPUrIVreQb5tLHbd9eve) |
| 4 | `tiny-string-copy.cpp` | 6.1 节：自定义复制构造函数为新对象申请独立存储并复制字符，消除浅拷贝导致的双重释放 | [tiny-string-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnU8j7KxeND8cpi55Q8WtCPe) |
| 5 | `tiny-string-assign.cpp` | 7.4 节：复制赋值先检查自赋值、先把新数组备好再释放旧数组，失败时原对象不变（强异常保证） | [tiny-string-assign](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcn1GogERX9ingb6tb4uS7rbW) |
| 6 | `pt-param-copy.cpp` | 8.1 节：`show(TinyString copy)` 按值传参，形参 `copy` 与 `main` 的 `text` 各有自己的数组；调用后 `text` 仍要读，这次复制省不掉 | [pt-param-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnnKBEpCjjD3r90GNFfl7sWh) |
| 7 | `tiny-string-copy-cost.cpp` | 8.2.1 节：给已有对象赋一个临时对象，`trace` 打出三步——构造临时对象、复制赋值、临时对象析构，字符被写了两遍 | [tiny-string-copy-cost](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnD1yl0UBBHmbWmXwYHBpksg) |
| 8 | `swap-copy.cpp` | 8.2.2 节：C++11 之前的 `std::swap` 就是三步复制——一次复制构造加两次复制赋值，与手写的 `swap_step_by_step` 调用记录完全相同 | [swap-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnI9mH5NpD4TyMncM3kqoxeh) |
| 9 | `tiny-string-return.cpp` | 8.2.3 节：`operator+` 以私有构造一次分配、两次 `memcpy` 造出新串，返回时仍整串复制一遍；文件头注明须加 `-fno-elide-constructors` | [tiny-string-return](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnXgf97QPv7S4UQNI7xcSPSe) |
| 10 | `tiny-string-move-cost.cpp` | 8.3.1 节：同一处赋值补上移动赋值，调用记录从 `Copy Assignment` 变成 `Move Assignment`，临时对象不再引出第二个数组 | [tiny-string-move-cost](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnCPXbOVOZhKYqfehMTjKYHh) |
| 11 | `swap-move.cpp` | 8.3.2 节：手写三复制、`swap_by_move` 与 `std::swap` 三组记录对照——后两者都是 `Move Constructor` 加两次 `Move Assignment` | [swap-move](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnTkiFILSw9C8PntKXF8OXzb) |
| 12 | `tiny-string-return-move.cpp` | 8.3.3 节：类补上移动构造后，返回那一步从 `Copy Constructor` 变成 `Move Constructor`；默认编译下 NRVO 让这一行也消失（8.6 节） | [tiny-string-return-move](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnptLfFVdg346eVIcHOXcBmg) |
| 13 | `tiny-string-move.h` | 9.1 节：Rule of Five 的完整形态，析构、复制构造、复制赋值、移动构造、移动赋值齐备，移动用 `std::exchange` 取走资源并把源对象置空 | [tiny-string-move.h](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnbLXqeiQ7ZetOAmiPzuUNre) |
| 14 | `chat-message-zero.cpp` | 10.2 节：以两个 `std::string` 成员组合出 `ChatMessage`，不写任何特殊成员函数，资源安全由成员类型负责（Rule of Zero） | [chat-message-zero](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJCb0UXIHxCUCAkbyIp5B9f) |
| 15 | `tiny-string-index.cpp` | 11.1 节：一对 `operator[]` 与一对 `at()`，const 与非 const 分别借出可写与只读引用；`at(3)` 与 `at(-1)` 越界抛 `std::out_of_range`，`-1` 先转成 `18446744073709551615` | [tiny-string-index](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnTOFnxVUSKiT5nTGlJTR5cd) |
| 16 | `string-assign.cpp` | 11.2 节：同一个 `=` 的四种右操作数——临时 `std::string`、C 字符串、单个 `char`、`initializer_list`，都落到 `assign`，不必先造临时对象 | [string-assign](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnziqSiI6c7FNXv3zcMmOYNf) |
| 17 | `string-append.cpp` | 11.3 节：`+=` 的三个来源重载复用已有容量；自由函数 `+` 让 `"say " + greeting` 成立，写成成员函数就编不过 | [string-append](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnFuErj8OWktucmi9nzAcWoh) |
| 18 | `string-append-char-trap.cpp` | 11.3 节（陷阱示例）：`message += 69.96` 经隐式转换追加字符 `'E'`，默认选项下没有任何告警 | [string-append-char-trap](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnObNQW9GmNStbCYdG9xf12g) |
| 19 | `string-stream.cpp` | 11.4 节：`setw` 对字符串整体生效；`>>` 遇空白即停，`place` 只拿到 `New`、`York` 留在流里；空流置 `failbit` | [string-stream](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcntKQqY5VPGgokrZPdZpXltd) |
| 20 | `tiny-string-stream.cpp` | 11.4 节：为 `TinyString` 补 `operator<<` 与 `operator>>`，输入借 `std::string` 缓冲再整体替换，逼出默认构造与按值加 `swap` 的复制赋值 | [tiny-string-stream](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnON1ATjRXuTmKHQbn4VPkEh) |
| 21 | `string-compare.cpp` | 11.5 节：`<=>` 按码元值做字典序、返回 `std::strong_ordering`，因此 `"Apple" < "apple"` 为真 | [string-compare](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcn9oss4kDLe1IGJxPe0o2Seb) |
| 22 | `string-literal.cpp` | 11.6 节：`"..."s` 把长度留在编译期，内嵌空字符保真（size 8 而 `strlen` 为 3），结果类型是 `std::string`；`""sv` 才是零分配的视图 | [string-literal](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcniBkfI3kjT2zIx4kJcElXle) |
| 23 | `string-literal-overload.cpp` | 11.6 节：`take("abc")` 在 `std::string` 与 `std::string_view` 两个重载间二义，写成 `"abc"s` 与 `"abc"sv` 即在调用点消歧 | [string-literal-overload](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnd26NoKTtwx0c3WlCfzMN1f) |
| 24 | `tiny-string-literal.cpp` | 11.6 节：自定义后缀 `operator""_ts` 接住原文指针与长度，逼出带长度的构造函数，后 5 个字符不再被 `strlen` 丢掉 | [tiny-string-literal](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcn6eiabwrlFr2ftfT61f0p1c) |
| 25 | `field-ref.cpp` | 12.1 节（WRONG）：成员存 `const std::string&` 并绑定到临时对象，临时对象销毁后悬空；编译零警告、输出仍正确，恰是它危险的地方 | [field-ref](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnvKUuWxAxzUMpu9yV5KBnNb) |
| 26 | `field-own.cpp` | 12.1 节：改为按值接收再 `std::move` 进成员，Field 自己持有存储；调用点与上一版逐字相同 | [field-own](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcn9r8SnFobHJwoRYoR3cdzdd) |
| 27 | `print-text-copy.cpp` | 12.2 节：形参为 `std::string`，左值实参与字符串字面量各付一次分配与复制 | [print-text-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJKy3wYO5YCiWJAICXWur1g) |
| 28 | `print-text-ref.cpp` | 12.2 节：形参改为 `const std::string&`，左值只绑定不复制，但字面量仍要构造临时对象 | [print-text-ref](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnDqNYDRvzdxoINTemlFgkbd) |
| 29 | `print-text-view.cpp` | 12.2 节：形参改为 `std::string_view`，左值、指针与字面量三种实参都只借用、不分配 | [print-text-view](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnvzuKrUMy2qPYEdwzNUFaxc) |
| 30 | `field-view.cpp` | 12.3 节：在已有缓冲区上用 `find`／`substr`／`remove_prefix`／`remove_suffix` 做不分配的只读字段解析 | [field-view](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJ2ZF15xA9ZzexRopOkA7Hh) |
| 31 | `string-view-dangling.cpp` | 12.4 节（WRONG）：悬空视图的三个来源——返回局部对象的视图、绑定临时对象、用视图作成员；只做编译检查，不进入运行路径 | [string-view-dangling](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcncf7l3VILJPzEr8t8432Hbb) |

## 编译与运行

统一使用讲义中的严格警告选项（MinGW-w64 UCRT 的 GCC 16.2.0，默认 C++20）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic your_file.cpp -o your_file
./your_file
```

本讲完整的 Rule of Five 实现只有 `tiny-string-move.h` 一个文件，第 8 章的六份示例各自内嵌所需的那部分类。8.2.3 与 8.3.3 的两个返回示例要量“最坏情况”，须关掉 NRVO：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -fno-elide-constructors tiny-string-return.cpp -o tiny-string-return
g++ -std=c++20 -Wall -Wextra -Wpedantic -fno-elide-constructors tiny-string-return-move.cpp -o tiny-string-return-move
```

两个文件开头各有一段 `// Build note` 注释，提示的正是这条编译选项。`string-view-dangling.cpp` 没有 `main`，只做编译检查：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -c string-view-dangling.cpp -o string-view-dangling.o
```

## 输出核对

30 个 `.cpp` 与 1 个头文件均以 `g++ -std=c++20 -Wall -Wextra` 编译，可运行程序零警告，运行输出与讲义“预期输出”逐字一致。几点需要说明：

- `tiny-string-return.cpp` 与 `tiny-string-return-move.cpp` 的预期输出对应 `-fno-elide-constructors`；去掉该选项重编 `tiny-string-return-move.cpp`，返回那一步的 `Call Move Constructor` 整行消失，与 8.6 节“NRVO 生效”的描述一致。
- `pt-param-copy.cpp`、`print-text-ref.cpp`、`field-ref.cpp` 三者在讲义中没有独立输出块：前两个的结果按 8.1 节与 12.2 节正文（实跑为 `hello`／`after call: hello`，以及 `[hello]`／`[world]`），`field-ref.cpp` 的输出由 12.1 节正文给出（`[a string long enough to live on the heap]`）。
- `field-ref.cpp` 是悬空引用的错误示例：编译零警告、运行也打印出正确内容；按 12.1 节的说法，这只是“这一次那块内存没被覆盖”的巧合。
- `string-view-dangling.cpp` 仅 `-c` 编译，零警告；三个示例的生命周期错误不在编译期暴露，与 12.4 节“编译器不会为这三处都报警”的说明一致。

## PDF 导出

各源文件按上表顺序导出为带语法高亮的单独 PDF（`pandoc` + `xelatex`，`-V CJKmainfont="Microsoft YaHei"`），并合并为 `pdf/9-string.pdf`；导出脚本见 `export_pdf.py`。头文件与同名 `.cpp` 的 PDF 重名，故头文件的单独 PDF 记为 `tiny-string-move-h.pdf`。

| 顺序 | 单独 PDF | 合并 PDF |
|------|----------|----------|
| 1 | `pdf/string-value-semantics.pdf` | `pdf/9-string.pdf` |
| 2 | `pdf/tiny-string-alloc.pdf` | `pdf/9-string.pdf` |
| 3 | `pdf/tiny-string-dtor.pdf` | `pdf/9-string.pdf` |
| 4 | `pdf/tiny-string-copy.pdf` | `pdf/9-string.pdf` |
| 5 | `pdf/tiny-string-assign.pdf` | `pdf/9-string.pdf` |
| 6 | `pdf/pt-param-copy.pdf` | `pdf/9-string.pdf` |
| 7 | `pdf/tiny-string-copy-cost.pdf` | `pdf/9-string.pdf` |
| 8 | `pdf/swap-copy.pdf` | `pdf/9-string.pdf` |
| 9 | `pdf/tiny-string-return.pdf` | `pdf/9-string.pdf` |
| 10 | `pdf/tiny-string-move-cost.pdf` | `pdf/9-string.pdf` |
| 11 | `pdf/swap-move.pdf` | `pdf/9-string.pdf` |
| 12 | `pdf/tiny-string-return-move.pdf` | `pdf/9-string.pdf` |
| 13 | `pdf/tiny-string-move-h.pdf` | `pdf/9-string.pdf` |
| 14 | `pdf/chat-message-zero.pdf` | `pdf/9-string.pdf` |
| 15 | `pdf/tiny-string-index.pdf` | `pdf/9-string.pdf` |
| 16 | `pdf/string-assign.pdf` | `pdf/9-string.pdf` |
| 17 | `pdf/string-append.pdf` | `pdf/9-string.pdf` |
| 18 | `pdf/string-append-char-trap.pdf` | `pdf/9-string.pdf` |
| 19 | `pdf/string-stream.pdf` | `pdf/9-string.pdf` |
| 20 | `pdf/tiny-string-stream.pdf` | `pdf/9-string.pdf` |
| 21 | `pdf/string-compare.pdf` | `pdf/9-string.pdf` |
| 22 | `pdf/string-literal.pdf` | `pdf/9-string.pdf` |
| 23 | `pdf/string-literal-overload.pdf` | `pdf/9-string.pdf` |
| 24 | `pdf/tiny-string-literal.pdf` | `pdf/9-string.pdf` |
| 25 | `pdf/field-ref.pdf` | `pdf/9-string.pdf` |
| 26 | `pdf/field-own.pdf` | `pdf/9-string.pdf` |
| 27 | `pdf/print-text-copy.pdf` | `pdf/9-string.pdf` |
| 28 | `pdf/print-text-ref.pdf` | `pdf/9-string.pdf` |
| 29 | `pdf/print-text-view.pdf` | `pdf/9-string.pdf` |
| 30 | `pdf/field-view.pdf` | `pdf/9-string.pdf` |
| 31 | `pdf/string-view-dangling.pdf` | `pdf/9-string.pdf` |

# 9-string

第 9 讲：字符串与资源管理（string & resource ownership）。先观察标准库 `std::string` 的值语义，再手写教学版 `TinyString`，沿“动态存储 → 析构函数与 RAII → 深拷贝 → 复制赋值 → 移动语义”逐步暴露并修复资源泄漏、浅拷贝、自赋值与异常安全、不必要深拷贝；随后把 `std::string` 的运算符接口收在第 11 章（`[]`、`=`、`+=` 与 `+`、流、`<=>`、`""s`），最后回到 Rule of Three / Five / Zero，并以 `std::string_view` 对照“拥有者”与“视图”。全部示例为 C++20 代码。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `string-value-semantics.cpp` | 2.1 节：`std::string` 的值语义——修改副本首字符后原对象保持不变 | [string-value-semantics](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnRP0MZiWZHDrHbUON0eCfje) |
| 2 | `tiny-string-alloc.cpp` | 3.1 节：用 `char* data_` 与 `std::size_t size_` 持有 `new[]` 分配的字符数组，`c_str()`/`size()` 只读观察；尚无释放（3.3 节的泄漏来源） | [tiny-string-alloc](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJsYsv2j65162op8XzAQuOg) |
| 3 | `tiny-string-dtor.cpp` | 4.1 节：补上 `~TinyString()` 用 `delete[]` 与 `new[]` 配对，对象离开作用域即自动释放（RAII） | [tiny-string-dtor](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnalAPUrIVreQb5tLHbd9eve) |
| 4 | `tiny-string-copy.cpp` | 6.1 节：自定义复制构造函数为新对象申请独立存储并复制字符，消除浅拷贝导致的双重释放 | [tiny-string-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnU8j7KxeND8cpi55Q8WtCPe) |
| 5 | `tiny-string-assign.cpp` | 7.4 节：复制赋值先检查自赋值、先把新数组备好再释放旧数组，失败时原对象不变（强异常保证） | [tiny-string-assign](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcn1GogERX9ingb6tb4uS7rbW) |
| 6 | `pt-param-copy.cpp` | 8.1 节：按值传参必须复制形参，一次调用包含一次分配、一次复制与一次释放——移动语义的动机 | [pt-param-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnziGbFsiOAX9HBsidg9mjhe) |
| 7 | `tiny-string-move.cpp` | 8.4 节：演示移动构造与移动赋值，移动后源对象的 `size()` 为 0、文本为空；包含第 9.1 节的头文件 | [tiny-string-move](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnuBjVqiUotpAjdByCkkoXaf) |
| 8 | `tiny-string-move.h` | 9.1 节：Rule of Five 的完整形态，析构、复制构造、复制赋值、移动构造、移动赋值齐备，移动用 `std::exchange` 取走资源并把源对象置空 | [tiny-string-move.h](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnbLXqeiQ7ZetOAmiPzuUNre) |
| 9 | `chat-message-zero.cpp` | 10.2 节：以两个 `std::string` 成员组合出 `ChatMessage`，不写任何特殊成员函数，资源安全由成员类型负责（Rule of Zero） | [chat-message-zero](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJCb0UXIHxCUCAkbyIp5B9f) |
| 10 | `string-index.cpp` | 11.1 节：`operator[]` 的可写与只读两个重载——`text[0] = 'm'` 走非 const 版，`const std::string&` 形参走 const 版；`text[size()]` 返回末尾 `'\0'` 的引用 | [string-index](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnpMz9ZEelZ8oq0RImRcpMpc) |
| 11 | `tiny-string-index.cpp` | 11.1 节：把同一对重载补进 `TinyString`，`second[0] = 'c'` 只改副本，是 6.3 节“两块独立存储”在元素层面的证据 | [tiny-string-index](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnrkt6p0sM3zmAYYT0HpEOSS) |
| 12 | `tiny-string-index-const.cpp` | 11.1 节（错误示例，只做编译检查）：在 `const TinyString&` 形参上写 `text[0] = 'X'`，被 const 重载的返回类型拦住 | [tiny-string-index-const](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnEKNM7kW9zEvGShCQ5Cgizf) |
| 13 | `string-assign.cpp` | 11.2 节：同一个 `=` 的四种右操作数——临时 `std::string`、C 字符串、单个 `char`、`initializer_list`，都落到 `assign`，不必先造临时对象 | [string-assign](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnziqSiI6c7FNXv3zcMmOYNf) |
| 14 | `string-append.cpp` | 11.3 节：`+=` 的三个来源重载复用已有容量；自由函数 `+` 让 `"say " + greeting` 成立，写成成员函数就编不过 | [string-append](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnFuErj8OWktucmi9nzAcWoh) |
| 15 | `string-append-char-trap.cpp` | 11.3 节（陷阱示例）：`message += 69.96` 经隐式转换追加字符 `'E'`，默认选项下没有任何告警 | [string-append-char-trap](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnObNQW9GmNStbCYdG9xf12g) |
| 16 | `string-stream.cpp` | 11.4 节：`setw` 对字符串整体生效；`>>` 遇空白即停，`place` 只拿到 `New`、`York` 留在流里；空流置 `failbit` | [string-stream](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcntKQqY5VPGgokrZPdZpXltd) |
| 17 | `tiny-string-stream.cpp` | 11.4 节：为 `TinyString` 补 `operator<<` 与 `operator>>`，输入借 `std::string` 缓冲再整体替换，逼出默认构造与按值加 `swap` 的复制赋值 | [tiny-string-stream](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnON1ATjRXuTmKHQbn4VPkEh) |
| 18 | `string-compare.cpp` | 11.5 节：`<=>` 按码元值做字典序、返回 `std::strong_ordering`，因此 `"Apple" < "apple"` 为真 | [string-compare](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcn9oss4kDLe1IGJxPe0o2Seb) |
| 19 | `string-literal.cpp` | 11.6 节：`"..."s` 把长度留在编译期，内嵌空字符保真（size 8 而 `strlen` 为 3），结果类型是 `std::string`；`""sv` 才是零分配的视图 | [string-literal](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcniBkfI3kjT2zIx4kJcElXle) |
| 20 | `string-literal-overload.cpp` | 11.6 节：`take("abc")` 在 `std::string` 与 `std::string_view` 两个重载间二义，写成 `"abc"s` 与 `"abc"sv` 即在调用点消歧 | [string-literal-overload](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnd26NoKTtwx0c3WlCfzMN1f) |
| 21 | `tiny-string-literal.cpp` | 11.6 节：自定义后缀 `operator""_ts` 接住原文指针与长度，逼出带长度的构造函数，后 5 个字符不再被 `strlen` 丢掉 | [tiny-string-literal](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcn6eiabwrlFr2ftfT61f0p1c) |
| 22 | `field-ref.cpp` | 12.1 节（WRONG）：成员存 `const std::string&` 并绑定到临时对象，临时对象销毁后悬空；编译零警告、输出仍正确，恰是它危险的地方 | [field-ref](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnvKUuWxAxzUMpu9yV5KBnNb) |
| 23 | `field-own.cpp` | 12.1 节：改为按值接收再 `std::move` 进成员，Field 自己持有存储；调用点与上一版逐字相同 | [field-own](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcn9r8SnFobHJwoRYoR3cdzdd) |
| 24 | `print-text-copy.cpp` | 12.2 节：形参为 `std::string`，左值实参与字符串字面量各付一次分配与复制 | [print-text-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJKy3wYO5YCiWJAICXWur1g) |
| 25 | `print-text-ref.cpp` | 12.2 节：形参改为 `const std::string&`，左值只绑定不复制，但字面量仍要构造临时对象 | [print-text-ref](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnDqNYDRvzdxoINTemlFgkbd) |
| 26 | `print-text-view.cpp` | 12.2 节：形参改为 `std::string_view`，左值、指针与字面量三种实参都只借用、不分配 | [print-text-view](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnvzuKrUMy2qPYEdwzNUFaxc) |
| 27 | `field-view.cpp` | 12.3 节：在已有缓冲区上用 `find`／`substr`／`remove_prefix`／`remove_suffix` 做不分配的只读字段解析 | [field-view](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJ2ZF15xA9ZzexRopOkA7Hh) |
| 28 | `string-view-dangling.cpp` | 12.4 节（WRONG）：悬空视图的三个来源——返回局部对象的视图、绑定临时对象、用视图作成员；只做编译检查，不进入运行路径 | [string-view-dangling](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcncf7l3VILJPzEr8t8432Hbb) |

## 编译与运行

统一使用讲义中的严格警告选项（MinGW-w64 UCRT 的 GCC 16.2.0，默认 C++20）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic your_file.cpp -o your_file
./your_file
```

`tiny-string-move.cpp` 通过 `#include "tiny-string-move.h"` 使用第 9.1 节的完整实现，两者须位于同一目录。

两个错误示例不进入正常运行路径，只做编译检查：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -c tiny-string-index-const.cpp -o tiny-string-index-const.o
g++ -std=c++20 -Wall -Wextra -Wpedantic -c string-view-dangling.cpp -o string-view-dangling.o
```

`tiny-string-index-const.cpp` 按设计编译失败（`error: assignment of read-only location`），`string-view-dangling.cpp` 没有 `main`；两者都只用于验证“编译器是否把错误拦住”。

## 输出核对

27 个 `.cpp` 与 1 个头文件均以 `g++ -std=c++20 -Wall -Wextra` 编译，可运行程序零警告，运行输出与讲义“预期输出”逐字一致（含 `tiny-string-move.cpp` 第三行末尾的空格）。另有四点需要说明：

- `pt-param-copy.cpp`、`print-text-ref.cpp`、`field-ref.cpp` 三者在讲义中没有独立输出块：前两个的结果分别见 8.1 节与 12.2 节“预期输出与前一份逐字相同”的说明（实跑为 `hello` 与 `[hello]`／`[world]`），`field-ref.cpp` 的输出由 12.1 节正文给出（`[a string long enough to live on the heap]`）。
- `field-ref.cpp` 是悬空引用的错误示例：编译零警告、运行也打印出正确内容；按 12.1 节的说法，这只是“这一次那块内存没被覆盖”的巧合，没有任何保证。
- `tiny-string-index-const.cpp` 编译失败，GCC 报错正是 11.1 节引用的 `assignment of read-only location '(& text)->TinyString::operator[](0)'`。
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
| 7 | `pdf/tiny-string-move.pdf` | `pdf/9-string.pdf` |
| 8 | `pdf/tiny-string-move-h.pdf` | `pdf/9-string.pdf` |
| 9 | `pdf/chat-message-zero.pdf` | `pdf/9-string.pdf` |
| 10 | `pdf/string-index.pdf` | `pdf/9-string.pdf` |
| 11 | `pdf/tiny-string-index.pdf` | `pdf/9-string.pdf` |
| 12 | `pdf/tiny-string-index-const.pdf` | `pdf/9-string.pdf` |
| 13 | `pdf/string-assign.pdf` | `pdf/9-string.pdf` |
| 14 | `pdf/string-append.pdf` | `pdf/9-string.pdf` |
| 15 | `pdf/string-append-char-trap.pdf` | `pdf/9-string.pdf` |
| 16 | `pdf/string-stream.pdf` | `pdf/9-string.pdf` |
| 17 | `pdf/tiny-string-stream.pdf` | `pdf/9-string.pdf` |
| 18 | `pdf/string-compare.pdf` | `pdf/9-string.pdf` |
| 19 | `pdf/string-literal.pdf` | `pdf/9-string.pdf` |
| 20 | `pdf/string-literal-overload.pdf` | `pdf/9-string.pdf` |
| 21 | `pdf/tiny-string-literal.pdf` | `pdf/9-string.pdf` |
| 22 | `pdf/field-ref.pdf` | `pdf/9-string.pdf` |
| 23 | `pdf/field-own.pdf` | `pdf/9-string.pdf` |
| 24 | `pdf/print-text-copy.pdf` | `pdf/9-string.pdf` |
| 25 | `pdf/print-text-ref.pdf` | `pdf/9-string.pdf` |
| 26 | `pdf/print-text-view.pdf` | `pdf/9-string.pdf` |
| 27 | `pdf/field-view.pdf` | `pdf/9-string.pdf` |
| 28 | `pdf/string-view-dangling.pdf` | `pdf/9-string.pdf` |

28 个单独 PDF 共 35 页，与合并 PDF 的页数一致。

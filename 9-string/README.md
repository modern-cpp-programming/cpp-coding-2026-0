# 9-string

第 9 讲：字符串与资源管理（string & resource ownership）。先观察标准库 `std::string` 的值语义，再手写教学版 `TinyString`，沿“动态存储 → 析构函数与 RAII → 深拷贝 → 复制赋值 → 移动语义”逐步暴露并修复资源泄漏、浅拷贝、自赋值与异常安全、不必要深拷贝；最后回到 Rule of Three / Five / Zero，并以 `std::string_view` 对照“拥有者”与“视图”。全部示例为 C++20 代码。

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
| 10 | `print-text-copy.cpp` | 11.2 节：形参为 `std::string`，左值实参与字符串字面量各付一次分配与复制 | [print-text-copy](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJKy3wYO5YCiWJAICXWur1g) |
| 11 | `print-text-ref.cpp` | 11.2 节：形参改为 `const std::string&`，左值只绑定不复制，但字面量仍要构造临时对象 | [print-text-ref](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnDqNYDRvzdxoINTemlFgkbd) |
| 12 | `print-text-view.cpp` | 11.2 节：形参改为 `std::string_view`，左值、指针与字面量三种实参都只借用、不分配 | [print-text-view](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnvzuKrUMy2qPYEdwzNUFaxc) |
| 13 | `field-view.cpp` | 11.3 节：在已有缓冲区上用 `find`／`substr`／`remove_prefix`／`remove_suffix` 做不分配的只读字段解析 | [field-view](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcnJ2ZF15xA9ZzexRopOkA7Hh) |
| 14 | `string-view-dangling.cpp` | 11.4 节（WRONG）：悬空视图的三个来源——返回局部对象的视图、绑定临时对象、用视图作成员；只做编译检查，不进入运行路径 | [string-view-dangling](https://njusecourse.feishu.cn/wiki/AeP3wITOriW6BakzhV8cW8ZUnee#doxcncf7l3VILJPzEr8t8432Hbb) |

## 编译与运行

统一使用讲义中的严格警告选项（MinGW-w64 UCRT 的 GCC 16.2.0，默认 C++20）：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic your_file.cpp -o your_file
./your_file
```

`tiny-string-move.cpp` 通过 `#include "tiny-string-move.h"` 使用第 9.1 节的完整实现，两者须位于同一目录。`string-view-dangling.cpp` 是只用于静态分析的错误示例，没有 `main`，只做编译检查：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -c string-view-dangling.cpp -o string-view-dangling.o
```

## 输出核对

12 个可运行程序均以 `g++ -std=c++20 -Wall -Wextra` 编译通过且零警告，运行输出与讲义“预期输出”逐字一致（含 `tiny-string-move.cpp` 第三行末尾的空格）。另有两点需要说明：

- `pt-param-copy.cpp`：讲义未给出预期输出块，程序按 8.1 节的描述打印 `hello`。
- `string-view-dangling.cpp`：`-c` 编译零警告；三个示例的生命周期错误不在编译期暴露，与 11.4 节“编译器不会为这三处都报警”的说明一致。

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
| 10 | `pdf/print-text-copy.pdf` | `pdf/9-string.pdf` |
| 11 | `pdf/print-text-ref.pdf` | `pdf/9-string.pdf` |
| 12 | `pdf/print-text-view.pdf` | `pdf/9-string.pdf` |
| 13 | `pdf/field-view.pdf` | `pdf/9-string.pdf` |
| 14 | `pdf/string-view-dangling.pdf` | `pdf/9-string.pdf` |

14 个单独 PDF 共 18 页，与合并 PDF 的页数一致。

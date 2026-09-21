# 2-if

第 2 讲：分支/选择结构（`if`/`else`、`switch`/`case`）与逻辑表达式。

## 源文件列表

| 顺序 | 文件名 | 简介 | 飞书链接 |
|------|--------|------|----------|
| 1 | `min-of-two.cpp` | 求两个整数的最小值，演示 `if-else` 基本结构 | [min-of-two](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 2 | `min-of-three.cpp` | 求三个整数的最小值，演示嵌套 `if-else` | [min-of-three](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 3 | `adult-outside.cpp` | 写法一：变量声明在 `if` 外部（作用域泄漏问题） | [adult-outside](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 4 | `adult-inside.cpp` | 写法二：变量声明在 `if` 分支内部（无泄漏但重复计算） | [adult-inside](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 5 | `adult-if-init.cpp` | 写法三：`if` 带初始化器（C++17，作用域最小化） | [adult-if-init](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 6 | `leap-if-else.cpp` | 嵌套 `if-else` 判断闰年，引入 `bool` 标志变量 | [leap-if-else](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 7 | `leap-else-if.cpp` | 嵌套 `if-else` 判断闰年（从一般到特殊） | [leap-else-if](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 8 | `leap-elseif.cpp` | `else if` 链判断闰年，层次更浅更易读 | [leap-elseif](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 9 | `leap.cpp` | 逻辑表达式 `&&`/`||` 判断闰年，短路求值 | [leap](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 10 | `next-day.cpp` | 综合示例：输入年月日，输出下一天日期 | [next-day](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 11 | `days-of-month-verbose.cpp` | `switch/case` 逐月输出天数（verbose 版，代码重复且作用域过大） | [days-of-month-verbose](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 12 | `days-of-month-fallthrough.cpp` | `case` 聚合与 `[[fallthrough]]` 输出当月天数 | [days-of-month-fallthrough](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 13 | `days-of-month.cpp` | 块作用域限定 `leap`，示范 `case` 分组、`[[fallthrough]]` 与块作用域 | [days-of-month](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 14 | `temperature-control-outside.cpp` | `temperature` 声明在 `switch` 外部（作用域泄漏） | [temperature-control-outside](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |
| 15 | `temperature-control.cpp` | `switch` 带初始化器（C++17），温度区间分类控制 | [temperature-control](https://njusecourse.feishu.cn/wiki/UyiWwh9qaiXkeekffCXcZWGqnyh) |

## PDF 导出

各源文件按上表顺序导出为单独 PDF，并合并为 `pdf/2-if.pdf`。

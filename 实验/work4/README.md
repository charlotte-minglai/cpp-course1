# 作业4（实验四）　数组、指针和字符串

## 一、实验目的

1. 学习使用数组和数组对象；
2. 学习字符串数据的组织和处理；
3. 学习标准 C++ 库的使用；
4. 掌握指针的使用方法；
5. 通过 debug 观察指针及其指向对象的值；
6. 学习通过动态分配内存实现动态数组；
7. 分别使用字符数组和 `string` 类处理字符串的方法。

## 二、实验环境

| 项目 | 配置 |
| --- | --- |
| 操作系统 | Windows 11（10.0.26200） |
| 编译器 | MinGW-w64 GCC 8.1.0（g++，`-std=c++11 -Wall -Wextra`） |
| 编辑器 | Visual Studio Code + C/C++ 扩展（`ms-vscode.cpptools`） |
| 源码编码 | UTF-8；编译时用 `-fexec-charset=GBK` 保证中文控制台输出正常 |
| 项目组织 | 每个题目一个目录；类声明 `.h`、类实现 `.cpp`、测试 `main.cpp` 分开 |
| 数据模型 | Windows LLP64：`long` 4 字节、指针 8 字节 |

## 三、实验任务分解

本次实验按“课堂练习一（数组）→ 课堂练习二（指针）→ 课堂练习三（综合实例）→ 编程练习”展开，共 16 个程序。

### 3.1 课堂练习一　数组

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 1 | [01_static_vs_auto_array](src/01_static_vs_auto_array) | 静态局部数组与自动局部数组（Fig. 7.12） |
| 2 | [02_array_parameter](src/02_array_parameter) | 数组名作形参、数组元素按值传递（Fig. 7.13） |
| 3 | [03_const_array_parameter](src/03_const_array_parameter) | `const` 数组作形参、找错与改正（Fig. 7.14） |
| 4 | [04_gradebook_1d](src/04_gradebook_1d) | `GradeBook` 用一维数组存放成绩（Fig. 7.15～7.17） |
| 5 | [05_gradebook_2d](src/05_gradebook_2d) | `GradeBook` 用二维数组存放全班成绩（Fig. 7.22～7.24） |
| 6 | [06_selection_sort](src/06_selection_sort) | 选择排序、`const` 指针与引用传递（Fig. 8.13） |
| 7 | [07_function_pointer_sort](src/07_function_pointer_sort) | 函数指针实现多用途排序（Fig. 8.20） |

设计要点：

- 静态局部数组只在第一次执行到定义处时初始化一次，生存期持续到程序结束；自动局部数组每次调用都重新初始化，函数返回即销毁。
- 数组名作实参时退化为指向首元素的指针，`int b[]` 形参等价于 `int *b`；函数能直接修改原数组，但 `sizeof(b)` 只是指针大小，必须额外传入长度。
- `const int b[]` 约束的是所指元素，函数只能读不能写；这是“最小权限原则”的直接应用。
- `GradeBook` 用 `static const int students` 作为编译期常量；数组数据成员不能整体赋值，构造函数只能逐元素复制。
- 二维数组形参 `const int gradesArray[][tests]` 的第一维可以省略，第二维必须写出。
- `int * const p` 是常量指针：不能改指向，但可以改所指元素；`const int *p` 则相反。
- `bool (*compare)(int, int)` 是函数指针，函数名作实参时自动退化为函数指针。

运行结果（节选）：

```text
First call to each function:
array1[0] = 0  array1[1] = 0  array1[2] = 0
array1[0] = 5  array1[1] = 5  array1[2] = 5
Second call to each function:
array1[0] = 5  array1[1] = 5  array1[2] = 5
array1[0] = 10  array1[1] = 10  array1[2] = 10
```

```text
Effects of passing entire array by reference:
The values of the original array are:
  0  1  2  3  4
The values of the modified array are:
  0  2  4  6  8
a[3] before modifyElement: 6
Value of element in modifyElement: 12
a[3] after modifyElement: 6
```

`GradeBook` 一维版本输出平均分 84.90、最低分 68、最高分 100，80～89 分段 4 人；二维版本输出每个学生的三科平均分，全表最低分 65、最高分 100。

### 3.2 课堂练习二　指针

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 1 | [08_pointer_arithmetic](src/08_pointer_arithmetic) | 指针加减整数、两个指针相减（课件第 38～41 页） |
| 2 | [09_const_pointer_parameter](src/09_const_pointer_parameter) | 指向常量的指针作形参（Fig. 8.10） |

设计要点：

- 指针加 `n` 前进 `n * sizeof(所指类型)` 字节；`short` 占 2 字节，`long` 在 Windows 占 4 字节。
- 两个指针相减得到元素个数，不是字节数；结果取决于指针的静态类型。
- 只有指向同一数组（或数组末尾后一位）的指针相减才有定义；把 `short` 数组地址转成 `long*` 再运算属于未定义行为，只用于复现课件。
- `const int *p` 是指向常量的指针：`*p` 只读，`p` 可以改指向；`int * const p` 是常量指针，两者不要混淆。
- 函数只读实参时应使用指向常量的指针，既能承诺不修改，也能接收 `const` 实参。

运行结果（关键差值）：

```text
sizeof(short) = 2 bytes
(p1 + 1) - p1 = 1 element(s)
byte distance = 2 byte(s)
sizeof(long) = 4 bytes
(p2 + 1) - p2 = 1 element(s)
byte distance = 4 byte(s)
p4 - p3 = 4 element(s)
p6 - p5 = 2 element(s)
```

### 3.3 课堂练习三　综合实例：个人银行账户管理

目录：[10_bank_account](src/10_bank_account)，共 5 个文件：

| 文件 | 作用 |
| --- | --- |
| [date.h](src/10_bank_account/date.h) | `Date` 类声明：年、月、日、`totalDays`、闰年判断、日期差 |
| [date.cpp](src/10_bank_account/date.cpp) | 日期类实现：合法性检查、总天数计算、当月天数、输出 |
| [account.h](src/10_bank_account/account.h) | `SavingsAccount` 类声明：账号、余额、利率、上次日期、累计值、静态总额 |
| [account.cpp](src/10_bank_account/account.cpp) | 存取款、记账、错误提示、年息结算、显示 |
| [main.cpp](src/10_bank_account/main.cpp) | 主函数（课件中名为 `6_25.cpp`）：建立账户数组，模拟流水并结算 |

设计要点：

- 日期用 `totalDays` 表示从公元元年 1 月 1 日算起的第几天，`distance` 直接相减，O(1) 求日期差。
- 闰年判断：`(year % 4 == 0 && year % 100 != 0) || year % 400 == 0`；`getMaxDay` 用相邻两个“月初累计天数”之差得到当月天数。
- `DAYS_BEFORE_MONTH` 放在匿名 `namespace` 中，具有内部链接，只在本文件可见。
- 账号用 `std::string`，可以保留前导 0；`total` 是静态数据成员，所有账户共享，必须在类外定义。
- `record` 先把“余额 × 天数”累计到 `accumulation`，再更新余额，金额用 `floor(amount * 100 + 0.5) / 100` 四舍五入到分。
- `settle` 的年息 = 累计值 × 年利率 ÷ 上一年的天数；结算后清空 `accumulation`。
- 多个账户放在数组中，用循环统一结算和显示，避免为每个账户重复写代码。

运行结果：

```text
2008-11-1	#03755217 created
2008-11-1	#02342342 created
2008-11-5	#03755217	5000	5000	salary
2008-11-25	#02342342	10000	10000	sell stock 0323
2008-12-5	#03755217	5500	10500	salary
2008-12-20	#02342342	-4000	6000	buy a laptop

2009-1-1	#03755217	17.77	10517.8	interest
03755217	Balance: 10517.8
2009-1-1	#02342342	13.2	6013.2	interest
02342342	Balance: 6013.2
Total: 16531
```

第一个账户的利息：11-5 至 12-5 共 30 天余额 5000，12-5 至 1-1 共 27 天余额 10500，累计值 5000×30 + 10500×27 = 433500，乘以 0.015 再除以 2008 年的 366 天，得到 17.77。第二个账户利息 13.20。

### 3.4 编程练习

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 6-17 | [11_exercise_6_17](src/11_exercise_6_17) | 野指针：未初始化的指针不能解引用 |
| 6-18 | [12_exercise_6_18](src/12_exercise_6_18) | 内存泄漏：`new` 之后必须 `delete` |
| 6-20 | [13_exercise_6_20](src/13_exercise_6_20) | `SimpleCircle` 类：指针成员与三法则 |
| 6-21 | [14_exercise_6_21](src/14_exercise_6_21) | 统计英文句子中的字母个数 |
| 6-22 | [15_exercise_6_22](src/15_exercise_6_22) | 递归使字符串倒序 |
| 6-29 | [16_exercise_6_29](src/16_exercise_6_29) | `reinterpret_cast` 的越界写与类型安全问题 |

设计要点：

- 6-17：`int *p; *p = 9;` 中 `p` 未初始化，解引用是未定义行为；改正为指向已有对象或 `new` 后 `delete`。
- 6-18：`fn1` 中 `new int(5)` 后只返回 `*p`，堆内存地址丢失；改正为先取值、再 `delete p`，或直接使用自动变量。
- 6-20：`int *itsRadius` 需要深复制；按三法则实现复制构造函数、赋值运算符和析构函数，避免浅复制和双重 `delete`。
- 6-21：用 `getline` 读整行，`isalpha` 判断字母；传给 `isalpha` 前把 `char` 转成 `unsigned char`。
- 6-22：递归交换 `s[left]` 与 `s[right]`，再处理 `s[left+1..right-1]`；`left >= right` 时返回。
- 6-29：`double*` 指向 `int` 数组后，`*p = 5` 写入 8 字节，覆盖 `arr[0]` 和 `arr[1]`；输出 `0 1075052544 3`。

## 四、编译与运行

单文件程序：

```bash
cd 实验/work4/src/01_static_vs_auto_array
g++ -std=c++11 -Wall -Wextra -fexec-charset=GBK main.cpp -o app.exe
./app.exe
```

多文件程序（`04`、`05`、`10`、`13`）需要把同一目录下所有 `.cpp` 一起编译，例如：

```bash
cd 实验/work4/src/10_bank_account
g++ -std=c++11 -Wall -Wextra -fexec-charset=GBK date.cpp account.cpp main.cpp -o app.exe
./app.exe
```

`07_function_pointer_sort` 运行后先输入 `1` 或 `2` 选择升序/降序；`14_exercise_6_21` 运行后输入一条英文句子。

## 五、调试要点

- 在 `selectionSort` 的 `swap` 调用处设断点，观察 `i`、`smallest`、`index` 和数组元素的变化。
- 在“监视”窗口输入 `p1`、`p1 + 1`、`*p1`，观察指针值和所指对象值；注意 `p1 + 1` 的地址比 `p1` 大 `sizeof(short)` 字节。
- 对 `SimpleCircle` 的复制构造函数、赋值运算符、析构函数分别设断点，观察深复制和释放过程。
- 对 `GradeBook` 的 `getAverage` 设断点，观察 `total` 和返回值；二维版本还可以观察 `grades[student]` 退化为指针后的值。

## 六、实验总结

数组和指针的关系是本次实验的主线：数组名退化为首元素指针，使函数能原地修改数组，但也带来“长度必须另传”的约束；二维数组形参的第二维必须写出，因为编译器需要知道一行有多长。`const` 限定符要区分“指向常量”和“常量指针”，只读形参应声明为 `const`，这既是接口承诺，也是最小权限原则。动态内存方面，野指针、内存泄漏、浅复制与双重 `delete` 都源于“谁负责释放”没有说清楚；`SimpleCircle` 按三法则实现深复制后，对象之间才真正独立。函数指针把比较规则从排序算法中分离，递归把大问题分解为同类小问题；而 6-29 从反面说明，`reinterpret_cast` 绕过类型系统后，越界写和严格别名问题都可能发生，必须谨慎使用。

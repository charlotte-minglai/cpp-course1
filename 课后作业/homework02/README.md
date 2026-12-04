# 第二次课后作业：基础 I/O 与格式控制

> 题目见 [题目.png](题目.png)。

本次作业分三档：L1 练习 `cin`/`cout`、`getline` 混用和错误输入处理；L2 练习 `setw`、`fixed`、`setprecision`、进制输出等格式控制；L3 完成三道洛谷入门题、用 `stringstream` 切分 CSV，以及用文件流写日志。

环境：Windows 11 + MinGW-w64 GCC 8.1.0，`-std=c++17`，编译加 `-fexec-charset=GBK`。README 中的中文输出是程序真实输出经 `iconv -f GBK -t UTF-8` 转码后的结果。

## 基础题（必做）

### 1. 输入姓名，输出欢迎语

程序在 [`src/01_welcome_name/main.cpp`](src/01_welcome_name/main.cpp)。使用 `std::getline` 读取整行，而不是 `cin >> name`，这样姓名中的空格（如 “Alice Wang”）不会被截断。若输入为空行，则用“同学”作为默认称呼。

```cpp
std::string name;
std::cout << "请输入你的姓名：";
std::getline(std::cin, name);
if (name.empty()) name = "同学";
std::cout << "你好，" << name << "！欢迎来到 C++ 的世界。\n";
std::cout << "你的姓名长度是 " << name.size() << " 个字节。\n";
```

运行命令：

```bash
printf 'Alice Wang\n' | ./app.exe
```

**运行结果**（`src/01_welcome_name`）：

```text
请输入你的姓名：你好，Alice Wang！欢迎来到 C++ 的世界。
你的姓名长度是 10 个字节。
```

说明：`std::string::size()` 返回的是**字节数**，不是“字符数”。ASCII 姓名 “Alice Wang” 正好 10 字节；如果输入中文姓名，在 UTF-8 下每个汉字通常占 3 字节，在 GBK 下占 2 字节，`size()` 的结果会大于肉眼看到的字数。要按“字符”计数应使用 `std::wstring` 或 UTF-8 解码库。提示语末尾没有换行，所以用户输入会紧跟在提示后面，这是交互式程序的常见现象；若希望输入后换行，可在提示后加 `'\n'` 或 `std::flush`。

### 2. 读入 3 个整数，输出平均数

程序在 [`src/02_average_three/main.cpp`](src/02_average_three/main.cpp)。同时输出整数除法和浮点除法的结果，直观展示 `(a+b+c)/3` 与 `(a+b+c)/3.0` 的差别。

```cpp
int a, b, c;
std::cin >> a >> b >> c;
int integer_average = (a + b + c) / 3;       // 整数除法，向零截断
double real_average = (a + b + c) / 3.0;     // 3.0 把整个表达式提升为 double
std::cout << std::fixed << std::setprecision(2) << real_average;
```

运行命令：

```bash
printf '80 85 91\n' | ./app.exe
```

**运行结果**（`src/02_average_three`）：

```text
请输入三个整数（用空格分隔）：你输入的是：80 85 91
整数除法结果：(a + b + c) / 3 = 85
浮点平均数（保留 2 位小数）：85.33
```

说明：

1. `(80 + 85 + 91) / 3` 中三个操作数都是 `int`，结果为 `256 / 3 = 85`，小数部分被截掉；写成 `/ 3.0` 后，`3.0` 是 `double`，`int` 会自动转换为 `double`，结果才是 `85.3333...`。
2. `std::fixed` 表示“定点表示”，`std::setprecision(2)` 在 `fixed` 下表示**小数点后 2 位**，所以输出 `85.33`。
3. 如果要处理更大的数，`a + b + c` 可能溢出 `int`；稳妥写法是先转成 `long long` 或 `double` 再相加。
4. 输入失败时（例如输入字母），`cin >> a` 会设置 `failbit`，程序给出错误提示并返回 1，不会继续使用未初始化的值。

### 3. 尝试 `>>` 与 `getline` 混用

程序在 [`src/03_mix_cin_getline/main.cpp`](src/03_mix_cin_getline/main.cpp)。这是 C++ 输入中最经典的坑：`cin >> age` 只读走数字 `42`，**把行末的换行符 `'\n'` 留在缓冲区**；紧接着 `getline` 看到这个换行符，就认为“这一行已经结束”，于是读到一个空字符串。

程序用 `istringstream` 复现错误和正确写法，再在标准输入上按正确顺序读取：

```cpp
// 错误：>> 后直接 getline
in >> age;
std::getline(in, name);        // name 为空

// 正确：先丢掉本行剩余字符（包括换行）
in >> age;
in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
std::getline(in, name);        // name = "Alice Wang"
```

运行命令：

```bash
printf '42\nAlice Wang\n' | ./app.exe
```

**运行结果**（`src/03_mix_cin_getline`）：

```text
[错误示范] age = 42, getline 得到的 name 为空: yes
[正确示范] age = 42, name = Alice Wang
请输入年龄：请输入姓名：你好，Alice Wang，你今年 42 岁。
```

说明：

1. `ignore(n, '\n')` 会最多丢弃 `n` 个字符，直到遇到 `'\n'` 并把它也丢掉；`std::numeric_limits<std::streamsize>::max()` 表示“不限制个数”，所以能把本行剩余内容全部清空。
2. 如果先 `getline` 再 `>>`，一般不会出现这个问题，因为 `getline` 会把换行符读走；但混用时必须清楚“谁留下了换行符”。
3. 更稳妥的工程写法是**统一用一种输入方式**：要么全部用 `getline` 读成字符串再解析，要么全部用 `>>` 且不读含空格的字符串。
4. 如果 `getline` 之前刚用过 `cin >>`，除了 `ignore`，还要检查 `cin` 是否处于 `fail` 状态；必要时先 `cin.clear()`。

### 4. 错误输入时优雅提示

程序在 [`src/04_error_input/main.cpp`](src/04_error_input/main.cpp)。目标：输入 `abc` 时不能死循环，也不能让后续读取一直失败；要清状态、丢掉坏字符、重新提示，直到读到 0～150 的整数或输入结束。

```cpp
while (true) {
    std::cout << "请输入 0 到 150 之间的年龄：";
    if (std::cin >> age) {
        if (age >= 0 && age <= 150) break;
        std::cout << "数值 " << age << " 超出范围，请重新输入。\n";
    } else {
        std::cout << "这不是一个整数，请重新输入。\n";
        std::cin.clear();   // 清除 failbit，否则后续输入全部失效
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (std::cin.eof()) { /* 输入结束，退出 */ }
}
```

运行命令：

```bash
printf 'abc\n25\n' | ./app.exe
```

**运行结果**（`src/04_error_input`）：

```text
请输入 0 到 150 之间的年龄：这不是一个整数，请重新输入。
请输入 0 到 150 之间的年龄：输入有效，年龄 = 25。
```

说明：

1. `cin >> age` 失败时会设置 `failbit`，并且**不会**消耗掉导致失败的字符 `abc`。如果只 `clear()` 不 `ignore()`，下一次读取还会读到 `abc`，形成死循环。
2. `clear()` 恢复流的状态，`ignore()` 丢掉当前行剩余字符，两者缺一不可。
3. 数值超范围（如 200）时 `cin` 本身没有失败，只是业务校验不通过；此时不需要 `clear()`，但仍要 `ignore()` 掉换行，避免影响下一次读取。
4. 用 `cin.eof()` 检测输入结束，避免在交互式终端里按 Ctrl+Z/Ctrl+D 后程序卡死；本程序在 EOF 时打印提示并返回 1。
5. 如果输入 `12abc`，`>>` 会先成功读出 12，把 `abc` 留在缓冲区；下一次读取会失败。这也是为什么“按行读取再解析”往往比“直接 `>>` 更可控”。

## 进阶题（熟练）

### 1. 输出乘法表并对齐

程序在 [`src/05_multiplication_table/main.cpp`](src/05_multiplication_table/main.cpp)。外层循环控制行 `i`，内层 `j` 从 1 到 `i`，用 `std::setw` 固定列宽：

```cpp
for (int i = 1; i <= 9; ++i) {
    for (int j = 1; j <= i; ++j) {
        std::cout << std::setw(2) << j << "x" << std::setw(2) << i << "="
                  << std::setw(3) << i * j << "  ";
    }
    std::cout << '\n';
}
```

`setw(2)` 保证乘数至少占 2 个字符宽，`setw(3)` 保证乘积至少占 3 个字符宽；`setw` 只对**下一次**输出生效，所以每个字段都要单独写。输出是下三角，符合 9x9 乘法表习惯。

**运行结果**（`src/05_multiplication_table`）：

```text
9x9 乘法表（下三角）
 1x 1=  1  
 1x 2=  2   2x 2=  4  
 1x 3=  3   2x 3=  6   3x 3=  9  
 1x 4=  4   2x 4=  8   3x 4= 12   4x 4= 16  
 1x 5=  5   2x 5= 10   3x 5= 15   4x 5= 20   5x 5= 25  
 1x 6=  6   2x 6= 12   3x 6= 18   4x 6= 24   5x 6= 30   6x 6= 36  
 1x 7=  7   2x 7= 14   3x 7= 21   4x 7= 28   5x 7= 35   6x 7= 42   7x 7= 49  
 1x 8=  8   2x 8= 16   3x 8= 24   4x 8= 32   5x 8= 40   6x 8= 48   7x 8= 56   8x 8= 64  
 1x 9=  9   2x 9= 18   3x 9= 27   4x 9= 36   5x 9= 45   6x 9= 54   7x 9= 63   8x 9= 72   9x 9= 81  
```

说明：`setw` 默认右对齐；若想左对齐可加 `std::left`。中文字符在 GBK 控制台中占两个字节宽度，用 `setw` 对齐中文时列宽会“虚胖”，所以表格类输出通常用英文表头或手工补空格。

### 2. 打印十六进制和八进制

程序在 [`src/06_radix_output/main.cpp`](src/06_radix_output/main.cpp)。关键操纵符：

- `std::hex` / `std::oct` / `std::dec`：切换整数的输出进制；
- `std::showbase`：十六进制加 `0x`、八进制加前导 `0`；
- `std::uppercase`：十六进制的 `a`～`f` 和前缀 `0x` 变大写；
- `std::setw(12)`：每列统一宽度。

```cpp
std::cout << std::showbase << std::uppercase;
for (int v : values) {
    std::cout << std::dec << std::setw(12) << v
              << std::oct << std::setw(12) << v
              << std::hex << std::setw(12) << v << '\n';
}
std::cout << std::dec << std::noshowbase << std::nouppercase;
```

注意：进制状态会**一直保留**，影响后续所有整数输出，所以程序末尾显式恢复 `dec`、`noshowbase`、`nouppercase`。这是很多人调试时“为什么后面的数字全变成十六进制”的原因。

**运行结果**（`src/06_radix_output`）：

```text
decimal            octal         hex
------------------------------------
           0           0           0
           8         010         0X8
          15         017         0XF
          26         032        0X1A
         255        0377        0XFF
        2025       03751       0X7E9
恢复十进制后：2025 = 2025
```

校验：`2025 = 3×512 + 7×64 + 5×8 + 1 = 03751₈`；`2025 = 7×256 + 14×16 + 9 = 0x7E9`。十六进制前缀被 `uppercase` 变成了 `0X`，这是标准行为。

### 3. 固定小数 2 位的金额表

程序在 [`src/07_money_table/main.cpp`](src/07_money_table/main.cpp)。金额必须用定点小数显示，否则 `45.5` 会显示成 `45.5`，不符合财务表格“两位小数”的习惯：

```cpp
std::cout << std::fixed << std::setprecision(2);
std::cout << std::left << std::setw(16) << "item"
          << std::right << std::setw(14) << "amount (CNY)" << '\n';
for (const Item& item : items) {
    std::cout << std::left << std::setw(16) << item.name
              << std::right << std::setw(14) << item.amount << '\n';
}
```

`std::fixed` 与 `std::setprecision(2)` 组合表示“小数点后固定 2 位”，不足补 0；`std::left`/`std::right` 控制名称左对齐、金额右对齐，`setw` 控制列宽。

**运行结果**（`src/07_money_table`）：

```text
item              amount (CNY)
------------------------------
textbook                 45.50
lab report               12.35
printing                  0.80
total                    58.65
------------------------------
format          fixed, 2 decimals
```

说明：

1. 金额用 `double` 演示格式控制；真实财务系统应使用“整数分”或定点小数库，避免二进制浮点误差（例如 `0.1 + 0.2 != 0.3`）。
2. `setprecision` 的含义随格式变化：`fixed` 下是小数位数，`defaultfloat` 下是有效数字位数。这一点下一题会专门对比。
3. `setw` 只作用于下一次输出，表头和每一行都要重新设置。

### 4. 控制 3 位有效数字

程序在 [`src/08_significant_digits/main.cpp`](src/08_significant_digits/main.cpp)。同一个 `setprecision(3)` 在三种格式下含义不同：

| 格式 | `setprecision(3)` 的含义 | 1234.567 的输出 |
| --- | --- | --- |
| `defaultfloat`（默认） | 最多 3 位**有效数字** | `1.23e+03` |
| `scientific` | 小数点后 3 位 | `1.235e+03` |
| `fixed` | 小数点后 3 位 | `1234.567` |

**运行结果**（`src/08_significant_digits`）：

```text
defaultfloat + setprecision(3)：3 位有效数字
  1.23e+03
  12.3
  1.23
  0.00123
  1.23e-05

scientific + setprecision(3)：小数点后 3 位
  1.235e+03
  1.235e+01
  1.235e+00
  1.235e-03
  1.235e-05

fixed + setprecision(3)：小数点后 3 位
  1234.567
  12.346
  1.235
  0.001
  0.000

恢复默认精度 6：1.23457
```

说明：

1. 默认格式下，`setprecision(3)` 数的是“从第一个非零数字开始的有效数字”。`1234.567` 保留 3 位有效数字是 `1.23×10³`；`0.00123456` 保留 3 位是 `0.00123`。
2. `scientific` 强制科学计数法，`setprecision(3)` 表示小数点后 3 位，所以 `1234.567` 变成 `1.235e+03`（最后一位四舍五入）。
3. `fixed` 下 `0.00123456` 只显示到小数点后 3 位，得到 `0.001`；`0.0000123456` 得到 `0.000`，信息全部丢失。这说明**定点格式不适合表示跨度很大的数**。
4. 程序末尾用 `std::defaultfloat` 和 `setprecision(6)` 恢复默认状态；`defaultfloat` 是 C++11 引入的操纵符，GCC 8.1 支持。

## 挑战题（拓展）

### 1. 三道洛谷入门题

#### P1001 A+B Problem

题目：输入两个整数 `a`、`b`，输出 `a + b`。链接：<https://www.luogu.com.cn/problem/P1001>。

程序在 [`src/09_luogu_p1001/main.cpp`](src/09_luogu_p1001/main.cpp)。用 `long long` 保存，避免 `int` 相加溢出（题目数据范围较小，但养成习惯）。

```cpp
long long a, b;
std::cin >> a >> b;
std::cout << a + b << '\n';
```

输入 `1 2`，**运行结果**：

```text
3
```

#### P1421 小玉买文具

题目：班主任给小玉 `a` 元 `b` 角，一支签字笔 1 元 9 角（19 角），求最多能买多少支。链接：<https://www.luogu.com.cn/problem/P1421>。

程序在 [`src/10_luogu_p1421/main.cpp`](src/10_luogu_p1421/main.cpp)。把“元角”统一换成“角”，再做整数除法：

```cpp
const int total_jiao = a * 10 + b;
const int price_jiao = 19;
std::cout << total_jiao / price_jiao << '\n';
```

输入 `10 3`（103 角），**运行结果**：

```text
5
```

`103 / 19 = 5`，余 8 角，不够再买一支，所以答案是 5。整数除法自动向下取整，正好符合“最多能买多少支”。

#### P1425 小鱼的游泳时间

题目：小鱼从 `a` 时 `b` 分游到当天的 `c` 时 `d` 分，输出一共游了多少小时多少分钟。链接：<https://www.luogu.com.cn/problem/P1425>。

程序在 [`src/11_luogu_p1425/main.cpp`](src/11_luogu_p1425/main.cpp)。先统一换算成分钟，再拆回小时和分钟：

```cpp
const int start = a * 60 + b;
const int finish = c * 60 + d;
const int total = finish - start;
std::cout << total / 60 << ' ' << total % 60 << '\n';
```

输入 `12 50 19 10`，**运行结果**：

```text
6 20
```

`19:10 - 12:50 = 6 小时 20 分`。用“总分钟数”做减法可以自然处理跨小时借位，不需要分别对小时和分钟做借位判断。

### 2. 用 `stringstream` 切分 CSV

程序在 [`src/12_stringstream_csv/main.cpp`](src/12_stringstream_csv/main.cpp)。固定 CSV 数据：

```text
name,chinese,math,english
Alice,90,85,92
Bob,78,88,80
Carol,100,95,98
Dave,70,,75
```

核心是用 `std::getline(ss, field, ',')` 以逗号为分隔符逐个取字段：

```cpp
std::vector<std::string> split_csv(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ',')) fields.push_back(field);
    if (!line.empty() && line.back() == ',') fields.push_back("");
    return fields;
}
```

然后用 `std::stod` 把非空字段转成 `double`，累加求平均；空字段输出 `missing`，不参与平均分计算。

**运行结果**（`src/12_stringstream_csv`）：

```text
name       chinese      math   english   average
------------------------------------------------
Alice         90.0      85.0      92.0     89.00
Bob           78.0      88.0      80.0     82.00
Carol        100.0      95.0      98.0     97.67
Dave          70.0   missing      75.0     72.50
```

说明：

1. `getline(ss, field, ',')` 会吃掉分隔符，但**不会**为行尾的逗号产生最后一个空字段；代码里用 `line.back() == ','` 补一个空串，避免“最后一列为空”被漏掉。
2. `std::stod` 在字段不是合法数字时会抛 `std::invalid_argument`，本程序只处理了空字段；更健壮的版本应加 `try/catch` 或先用 `std::from_chars` 校验。
3. CSV 本身不支持字段内逗号；如果字段里可能有逗号，需要用双引号包裹并按 RFC 4180 解析，`stringstream` 的简单切分就不够了。
4. 输出列宽用 `setw` 控制；表头和数据行都手动设置，保证对齐。

### 3. 写日志（`ofstream` 追加写文件）

程序在 [`src/13_write_log/main.cpp`](src/13_write_log/main.cpp)。用 `std::ofstream` 以 `std::ios::app`（追加）模式写四行日志，时间戳来自 `std::time` + `std::strftime`；写完后关闭文件，再用 `std::ifstream` 逐行读回来验证，最后删除临时文件。

```cpp
std::ofstream fout(path, std::ios::app);
fout << timestamp() << " [INFO] program started\n";
fout << timestamp() << " [INFO] user=Alice action=login\n";
fout << timestamp() << " [WARN] disk usage 85%\n";
fout << timestamp() << " [INFO] program finished\n";
```

**运行结果**（`src/13_write_log`）：

```text
--- log content ---
2026-12-04 15:06:05 [INFO] program started
2026-12-04 15:06:05 [INFO] user=Alice action=login
2026-12-04 15:06:05 [WARN] disk usage 85%
2026-12-04 15:06:05 [INFO] program finished
lines = 4
remove app.log: ok
```

说明：

1. `std::ios::app` 表示追加；如果文件不存在会自动创建。若用默认的 `std::ios::out`，每次运行会截断旧内容。
2. 写入流离开作用域时析构函数会关闭文件；程序用一对花括号限定 `fout` 的生命周期，确保在读取之前数据已经 flush 到磁盘。
3. `std::remove` 来自 `<cstdio>`，删除成功返回 0。程序每次启动先删除上次的 `app.log`，保证输出稳定为 4 行；运行结束后又删掉，避免在仓库里留下临时文件。
4. 真实日志系统还需要考虑：时间戳时区、线程安全、日志级别过滤、文件轮转、写入失败检查。本例只演示最基本的“写—读—删”闭环。
5. 题目写法中的 `>> file` 指输出文件流（`ofstream`）的 `<<` 写入；不要和输入流提取运算符 `>>` 混淆。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_welcome_name` | 基础题 1 | `getline` 读整行姓名，输出欢迎语 |
| `src/02_average_three` | 基础题 2 | 三个整数求平均，对比整数/浮点除法 |
| `src/03_mix_cin_getline` | 基础题 3 | 复现 `>>` 后 `getline` 读到空串，并给出 `ignore` 修复 |
| `src/04_error_input` | 基础题 4 | `failbit` + `clear` + `ignore` 的错误输入循环 |
| `src/05_multiplication_table` | 进阶题 1 | `setw` 对齐的 9x9 乘法表 |
| `src/06_radix_output` | 进阶题 2 | `dec`/`oct`/`hex`、`showbase`、`uppercase` |
| `src/07_money_table` | 进阶题 3 | `fixed` + `setprecision(2)` 金额表 |
| `src/08_significant_digits` | 进阶题 4 | 3 位有效数字 vs 3 位小数 |
| `src/09_luogu_p1001` | 挑战题 1 | 洛谷 P1001 A+B |
| `src/10_luogu_p1421` | 挑战题 1 | 洛谷 P1421 小玉买文具 |
| `src/11_luogu_p1425` | 挑战题 1 | 洛谷 P1425 小鱼的游泳时间 |
| `src/12_stringstream_csv` | 挑战题 2 | `stringstream` 切 CSV、空字段处理 |
| `src/13_write_log` | 挑战题 3 | `ofstream` 写日志、`ifstream` 读回、删除临时文件 |

## 编译与验证

全部 13 个目录均用题目要求的命令编译并运行通过：

```bash
cd src/01_welcome_name
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
printf 'Alice Wang\n' | ./app.exe
```

需要标准输入的题目及示例输入：

| 目录 | 示例输入 |
| --- | --- |
| `01_welcome_name` | `Alice Wang` |
| `02_average_three` | `80 85 91` |
| `03_mix_cin_getline` | `42` 换行 `Alice Wang` |
| `04_error_input` | `abc` 换行 `25` |
| `09_luogu_p1001` | `1 2` |
| `10_luogu_p1421` | `10 3` |
| `11_luogu_p1425` | `12 50 19 10` |

其余程序不需要输入，直接 `./app.exe` 即可。所有程序均无编译警告；`13_write_log` 运行结束后会自动删除 `app.log`，不会在仓库中留下临时文件。

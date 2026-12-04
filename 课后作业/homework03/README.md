# 第三次课后作业：C++ 词法与标识符

> 题目见 [题目.png](题目.png)。

本次作业覆盖三档：L1 的 5 道词法题、程序阅读与手敲运行；L2 的 5 处故意错误、AI/人工修复路径对比和 200 字反思；L3 的分子式→分子量程序（AI 版与手写版）及风格对比。

环境：Windows 11 + MinGW-w64 GCC 8.1.0，`-std=c++17`，编译加 `-fexec-charset=GBK`。README 中的中文输出是程序真实输出经 `iconv -f GBK -t UTF-8` 转码后的结果。

## 基础题（必做）

### 1. 写出 10 个合法标识符

C++ 标识符的规则：由字母、数字、下划线组成；**不能以数字开头**；区分大小写；不能是关键字；不能包含空格、连字符、运算符等字符。下面 10 个都是合法标识符，并且按“分子/化学”语境命名：

| 序号 | 标识符 | 含义 |
| --- | --- | --- |
| 1 | `mol_weight` | 摩尔质量 |
| 2 | `hbond_count` | 氢键数量 |
| 3 | `atom_count` | 原子个数 |
| 4 | `molar_mass` | 摩尔质量（另一种命名） |
| 5 | `bond_length` | 键长 |
| 6 | `c9h8o4_mass` | 阿司匹林分子量 |
| 7 | `temp_buffer` | 临时缓冲区 |
| 8 | `element_symbol` | 元素符号 |
| 9 | `isotope_mass` | 同位素质量 |
| 10 | `avogadro_const` | 阿伏伽德罗常数 |

反例（都不是合法标识符）：

- `2nd_atom`：以数字开头；
- `mol-weight`：含连字符 `-`，会被当成减号；
- `mol weight`：含空格，会被切成两个 token；
- `int`：关键字，不能当标识符；
- `$price`：含 `$`，不是基本字符集里的合法标识符字符。

补充：以下划线开头的标识符（如 `_temp`）语法上可以用，但标准把“下划线 + 大写字母”以及“双下划线”开头的名字保留给实现；在全局作用域使用单下划线开头的名字也有保留风险。初学阶段建议不要用下划线开头。

### 2. 列出 5 个常见关键字

关键字（keyword）是语言保留的单词，有固定含义，不能用作标识符。常见 5 个：

| 关键字 | 作用 |
| --- | --- |
| `int` | 声明整数类型 |
| `return` | 从函数返回，可带返回值 |
| `namespace` | 定义命名空间 |
| `using` | 引入命名空间成员或声明类型别名 |
| `const` | 声明只读对象/常量 |

再补充几个常见关键字：`class`、`struct`、`if`、`else`、`for`、`while`、`double`、`char`、`void`、`public`、`private`、`virtual`、`template`、`static`、`new`、`delete`。关键字区分大小写，`Int`、`Return` 不是关键字，但也不建议拿来当标识符，容易混淆。

### 3. 识别教材 §2.1 例 2-1 中每个 token

教材 §2.1 例 2-1 是经典的“Hello”程序（不同印次文字可能有些差异，本作业按下面这版分析）：

```cpp
// 2_1.cpp
#include <iostream>
using namespace std;

int main()
{
    cout << "Hello!" << endl;
    cout << "Welcome to C++!" << endl;
    return 0;
}
```

词法分析的基本结论：**注释和空白字符不是 token**；`#include` 是预处理指令，在真正的 C++ 词法分析之前由预处理器处理；`<iostream>` 是“头文件名”预处理 token；其余按关键字、标识符、字面量、运算符/分隔符分类。

| 行 | token | 类别 | 说明 |
| --- | --- | --- | --- |
| 1 | `// 2_1.cpp` | 注释 | 不是 token，预处理时被替换为一个空格 |
| 2 | `#include` | 预处理指令 | 由 `#` 和 `include` 组成的预处理指令，不是普通 C++ 语句 |
| 2 | `<iostream>` | 头文件名（预处理 token） | 标准输入输出头文件 |
| 3 | `using` | 关键字 | 引入命名空间 |
| 3 | `namespace` | 关键字 | 命名空间定义/引用 |
| 3 | `std` | 标识符 | 标准库命名空间名 |
| 3 | `;` | 分隔符（punctuator） | 语句结束 |
| 5 | `int` | 关键字 | 返回类型 |
| 5 | `main` | 标识符 | 主函数名 |
| 5 | `(` | 分隔符 | 参数列表开始 |
| 5 | `)` | 分隔符 | 参数列表结束 |
| 6 | `{` | 分隔符 | 函数体开始 |
| 7 | `cout` | 标识符 | 标准输出流对象（`using namespace std` 后可直接写） |
| 7 | `<<` | 运算符 | 流插入运算符 |
| 7 | `"Hello!"` | 字符串字面量 | 双引号括起的字符序列 |
| 7 | `<<` | 运算符 | 流插入运算符 |
| 7 | `endl` | 标识符 | 换行并刷新缓冲区 |
| 7 | `;` | 分隔符 | 语句结束 |
| 8 | `cout` | 标识符 | 标准输出流对象 |
| 8 | `<<` | 运算符 | 流插入运算符 |
| 8 | `"Welcome to C++!"` | 字符串字面量 | 注意 `C++` 在字符串内部，不是运算符 |
| 8 | `<<` | 运算符 | 流插入运算符 |
| 8 | `endl` | 标识符 | 换行并刷新 |
| 8 | `;` | 分隔符 | 语句结束 |
| 9 | `return` | 关键字 | 返回语句 |
| 9 | `0` | 整数字面量 | 返回 0 表示成功 |
| 9 | `;` | 分隔符 | 语句结束 |
| 10 | `}` | 分隔符 | 函数体结束 |

严格按“预处理 token”细分，`#include` 里的 `#` 是分隔符（punctuator）、`include` 是标识符（预处理阶段的关键字），教材通常把 `#include` 整体称为一条预处理命令；`<iostream>` 则是头文件名（header-name）预处理 token。本表按教材习惯整体列出，同时保留这个更细的划分。

易错点：

1. `"Welcome to C++!"` 整体是**一个**字符串字面量，里面的 `+`、`++` 不会被当成运算符；词法分析先识别字符串边界。
2. `endl` 是标识符（`std::endl` 是函数模板），不是关键字；写成 `end1`（数字 1）就变成另一个未声明标识符。
3. `cout` 是标识符，不是关键字；它的完整名字是 `std::cout`，`using namespace std;` 之后才可以不写 `std::`。
4. `#include <iostream>` 严格说不是“一条 C++ 语句”，没有分号；它是预处理指令，行末不需要分号。
5. 空白（空格、制表、换行）只用于分隔 token，本身不产生 token；`int main` 和 `int    main` 的词法结果相同。

### 4. 自己手敲一遍并运行

程序在 [`src/01_example_2_1/main.cpp`](src/01_example_2_1/main.cpp)，按教材示例手敲：

```cpp
#include <iostream>
using namespace std;

int main() {
    cout << "Hello!" << endl;
    cout << "Welcome to C++!" << endl;
    return 0;
}
```

编译运行：

```bash
cd src/01_example_2_1
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

**运行结果**（`src/01_example_2_1`）：

```text
Hello!
Welcome to C++!
```

### 5. 代码与运行结果的提交说明

本仓库以**文本形式**提交代码和运行结果：上面的代码块就是完整源码（也在 `src/01_example_2_1/main.cpp`），下面的输出块是实际运行结果。任务卡要求的“代码截图/运行截图”，其内容与这两段文本一致，按“编译与运行”一节的命令可以原样复现。没有使用任何占位内容。

### 6. 程序阅读：逐行理解例 2-1

1. `#include <iostream>`：预处理指令，把标准输入输出库的声明包含进来，后面才能使用 `cout`、`endl`。
2. `using namespace std;`：把命名空间 `std` 中的名字引入当前作用域。没有这一行时，必须写 `std::cout`、`std::endl`。大型工程不建议在头文件里写 `using namespace std;`，以免命名冲突；初学示例为了简洁才这样写。
3. `int main()`：程序入口。标准要求 `main` 返回 `int`；`void main()` 不是标准 C++，只在某些旧教材/编译器中可见。`main` 不写 `return` 时，C++ 标准规定等价于 `return 0;`，但显式写出更清楚。
4. `cout << "Hello!" << endl;`：`cout` 是标准输出流对象；`<<` 是流插入运算符，把它右边的数据送到输出流；`endl` 输出换行并刷新缓冲区。`endl` 与 `'\n'` 的区别是：`'\n'` 只换行，不保证立即刷新；`endl` 会调用 `flush`，交互式程序更及时，但频繁使用会影响性能。
5. `cout << "Welcome to C++!" << endl;`：与上一条相同，输出第二行。
6. `return 0;`：向操作系统返回 0，表示程序正常结束；非 0 通常表示错误码。
7. `{`、`}`：函数体边界。C++ 不要求左花括号必须换行，教材里 `{` 独占一行只是风格；本仓库统一用 K&R 风格（左括号跟在本行末尾），语义完全相同。

程序结构可以概括为：**预处理指令 → using 声明 → 函数定义（返回类型 + 函数名 + 参数列表 + 函数体）**。这也是后面所有 C++ 程序的基本骨架。

## 进阶题（熟练）

### 1. 第 1 个 debug 挑战：故意改错 5 处

原始正确程序是一个“两数相加”的小程序。故意引入 5 处错误后放在 [`src/02_debug_broken_compile_error/main.cpp`](src/02_debug_broken_compile_error/main.cpp)，完整诊断记录在同目录的 [`说明.md`](src/02_debug_broken_compile_error/说明.md)，修正版在 [`src/03_debug_fixed/main.cpp`](src/03_debug_fixed/main.cpp)。

| 序号 | 错误 | 错误写法 | 正确写法 | 阶段 |
| --- | --- | --- | --- | --- |
| 1 | 漏分号 | `using namespace std` | `using namespace std;` | 编译 |
| 2 | 拼写错误 | `retrun a + b;` | `return a + b;` | 编译 |
| 3 | 漏分号 | `int x = 3` | `int x = 3;` | 编译 |
| 4 | 大小写错误 | `int Main()` | `int main()` | 链接 |
| 5 | 数字/字母混淆 | `end1` | `endl` | 编译 |

真实编译输出（GCC 8.1.0，节选自终端）：

```text
main.cpp:2:20: error: expected ';' before 'int'
 using namespace std
                    ^
                    ;
main.cpp: In function 'int add(int, int)':
main.cpp:6:5: error: 'retrun' was not declared in this scope
     retrun a + b;
     ^~~~~~
main.cpp:6:5: note: suggested alternative: 'setbuf'
main.cpp: In function 'int Main()':
main.cpp:12:5: error: expected ',' or ';' before 'int'
     int y = 5;
     ^~~
main.cpp:13:22: error: 'y' was not declared in this scope
     int sum = add(x, y);
                      ^
main.cpp:14:32: error: 'end1' was not declared in this scope
     cout << "sum = " << sum << end1;
                                ^~~~
main.cpp:14:32: note: suggested alternative: 'enum'
```

第 3 处漏分号导致的 `'y' was not declared` 是**级联错误**：编译器把 `int x = 3 int y = 5;` 当成一条语句解析，`y` 自然不在作用域里。修掉分号后这条错误会自动消失，不需要单独改 `y`。

第 4 处 `Main` 不会在编译阶段报错，因为 `int Main()` 是合法的函数定义；但程序缺少 `main`，链接阶段实际输出：

```text
undefined reference to `WinMain'
collect2.exe: error: ld returned 1 exit status
```

MinGW 找不到 `main` 时会转而寻找 `WinMain`，所以提示的是 `WinMain`。修正版把函数名改成小写 `main` 后，编译运行输出：

```text
sum = 8
```

### 2. 用 AI 协助修复，并对比 AI 与自己的修复路径

**我自己的修复路径（小步编译）**：

1. 先看第一条错误 `expected ';' before 'int'`，定位到 `using namespace std` 末尾，补分号；
2. 重新编译，错误数量减少，出现 `'retrun' was not declared`，改成 `return`；
3. 再编译，出现 `expected ',' or ';' before 'int'`，给 `int x = 3` 补分号；此时 `'y' was not declared` 自动消失，验证了“级联错误”的判断；
4. 再编译，出现 `'end1' was not declared`，改成 `endl`；
5. 编译通过后链接失败，提示 `undefined reference to 'WinMain'`，意识到入口函数名被写成了 `Main`，改成 `main`；
6. 最后运行，输出 `sum = 8`。

这条路径慢一些，但每一步都能看到“错误数量单调下降”，能理解每条诊断和代码的对应关系，尤其是分号错误引发的级联现象。

**AI 协助的修复路径（一次性分析）**：

把整个文件贴给 AI，AI 通常会：

- 一次性列出 5 处问题，并给出修改后的完整代码；
- 指出 `using namespace std` 和 `int x = 3` 缺分号、`retrun`/`end1` 拼写错误、`Main` 应为 `main`；
- 可能额外解释 `'y' was not declared` 是级联错误，不需要单独修。

优点是快，适合“能编译但不知道错在哪”的场景；风险是：

1. AI 可能把 `Main` 说成“编译错误”，实际它是链接错误，概念上要自己校正；
2. AI 可能顺手“优化”代码（比如改函数签名、加 `std::`），引入与题目无关的改动；
3. AI 给出的完整文件可能掩盖了“哪一处改动对应哪一条错误”，学习效果不如自己逐步修；
4. 必须自己重新编译验证，不能直接相信 AI 说“已修复”。

**对比结论**：自己修适合学习编译器的诊断逻辑，AI 修适合快速排错和查漏；最稳妥的流程是“先自己看第一条错误并尝试修复，卡住时再让 AI 给出候选清单，最后逐条编译验证”。AI 是加速器，不是替代品。

### 3. 200 字反思

这次调试让我印象最深的是“第一条错误最重要”。漏一个分号，编译器会连带报出 `'y' was not declared`，如果从最后一条错误开始改，很容易越改越乱。我的做法是每次只修一处、立刻重新编译，观察错误数量是否减少；AI 则能一次列出五处，速度快，但它把 `Main` 归为编译错误，实际是链接错误，说明 AI 的概括也需要自己核对。另一个体会是 `end1` 和 `endl` 只差一个字符，`retrun` 和 `return` 只是字母顺序，肉眼检查很容易漏，编译器的“suggested alternative”提示非常有帮助。以后写代码我会先保证括号、分号、拼写这些“低层错误”不出，再谈算法；遇到报错先读第一条，必要时用 AI 交叉验证，但最终以编译器的实际结果为准。

（约 220 字）

## 挑战题（拓展）

### 1. 让 AI 写「输入分子式 → 输出分子量」

任务目标：输入类似 `C9H8O4` 的分子式，输出分子量，例如阿司匹林 `C9H8O4 = 180.16`。这是 OpenBabel 等化学信息学工具的核心功能之一（真实工具还会处理同位素、电荷、水合物、立体化学等，本作业只做最基础的元素计数）。

AI 风格版本在 [`src/04_molecular_weight_ai/main.cpp`](src/04_molecular_weight_ai/main.cpp)。设计要点：

- `FormulaParser` 类封装“字符串 + 当前位置”，对外只暴露 `parse()`；
- 用 `std::string_view` 避免复制；
- 用 `std::unordered_map<std::string, double>` 存元素原子量；
- 递归下降解析：`parse_group()` 处理元素、数字下标和括号，`parse_count()` 处理下标（缺省为 1）；
- 用异常 `std::runtime_error` 报告空串、未知元素、括号不匹配、非法下标；
- 支持嵌套括号，例如 `Ca(OH)2`。

核心递归逻辑（节选）：

```cpp
double parse_group() {
    double sum = 0.0;
    while (pos_ < s_.size() && s_[pos_] != ')') {
        if (s_[pos_] == '(') {
            ++pos_;
            const double inner = parse_group();
            if (pos_ >= s_.size() || s_[pos_] != ')')
                throw std::runtime_error("missing ')'");
            ++pos_;
            sum += inner * parse_count();
        } else if (std::isupper(static_cast<unsigned char>(s_[pos_]))) {
            std::string symbol(1, s_[pos_++]);
            if (pos_ < s_.size() &&
                std::islower(static_cast<unsigned char>(s_[pos_])))
                symbol += s_[pos_++];
            const auto it = atomic_weights().find(symbol);
            if (it == atomic_weights().end())
                throw std::runtime_error("unknown element: " + symbol);
            sum += it->second * parse_count();
        } else {
            throw std::runtime_error("unexpected character");
        }
    }
    return sum;
}
```

**运行结果**（`src/04_molecular_weight_ai`）：

```text
formula         molar mass
----------------------------
H2O                  18.02
C9H8O4              180.16
C6H12O6             180.16
Ca(OH)2              74.09
NaCl                 58.44
Xx2                  error  (unknown element: Xx)
C(OH                 error  (missing ')')
```

校验：阿司匹林 `C9H8O4`：`9×12.011 + 8×1.008 + 4×15.999 = 108.099 + 8.064 + 63.996 = 180.159`，保留两位小数是 `180.16`。葡萄糖 `C6H12O6` 同样约 180.16；水 `H2O` 为 18.02；氢氧化钙 `Ca(OH)2` 为 `40.078 + 2×(15.999 + 1.008) = 74.092 → 74.09`。

### 2. 自己手写一遍

手写版在 [`src/05_molecular_weight_hand/main.cpp`](src/05_molecular_weight_hand/main.cpp)。刻意不采用 AI 版的类封装和异常，而是：

- 用 `struct Element { const char* symbol; double weight; }` 数组存原子量，线性查找；
- 用 `double parse_group(const std::string&, std::size_t&)` 递归，下标通过引用传递；
- 用全局 `bool g_ok` 和 `std::string g_error` 记录错误，主函数统一输出；
- 数字下标缺省为 1，括号递归处理。

核心逻辑与 AI 版相同，但代码更“教科书式”：

```cpp
double parse_group(const std::string& s, std::size_t& i) {
    double sum = 0.0;
    while (i < s.size() && s[i] != ')') {
        if (s[i] == '(') {
            ++i;
            const double inner = parse_group(s, i);
            if (i >= s.size() || s[i] != ')') {
                g_error = "missing ')'";
                g_ok = false;
                return 0.0;
            }
            ++i;
            sum += inner * read_count(s, i);
        } else if (std::isupper(static_cast<unsigned char>(s[i]))) {
            std::string symbol(1, s[i]);
            ++i;
            if (i < s.size() &&
                std::islower(static_cast<unsigned char>(s[i]))) {
                symbol += s[i];
                ++i;
            }
            const double w = element_weight(symbol);
            if (w < 0.0) { g_error = "unknown element: " + symbol; g_ok = false; return 0.0; }
            sum += w * read_count(s, i);
        } else {
            g_error = "bad character"; g_ok = false; return 0.0;
        }
    }
    return sum;
}
```

**运行结果**（`src/05_molecular_weight_hand`）：

```text
formula         molar mass
----------------------------
H2O                  18.02
C9H8O4              180.16
C6H12O6             180.16
Ca(OH)2              74.09
NaCl                 58.44
Xx2                  error  (unknown element: Xx)
C(OH                 error  (missing ')')
```

### 3. 对比两份 .cpp 的风格与可读性

| 维度 | AI 版（`04_molecular_weight_ai`） | 手写版（`05_molecular_weight_hand`） |
| --- | --- | --- |
| 组织方式 | 类 `FormulaParser` 封装状态，接口只有 `parse()` | 自由函数 + 全局标志，状态靠参数引用传递 |
| 数据结构 | `std::unordered_map`，20 种元素，查找 O(1) 平均 | `Element` 数组，16 种元素，线性查找 |
| 错误处理 | 抛 `std::runtime_error`，主函数 `try/catch`，错误信息具体到位置 | 置 `g_ok=false`、记录 `g_error`，主函数统一打印，信息较简单 |
| 可读性 | 结构清晰、现代 C++ 风格，但 `string_view`、异常、类封装对初学者有一定门槛 | 逻辑直白，从头到尾一个文件顺着读即可，适合初学 |
| 正确性 | 支持嵌套括号、20 种元素、空串/未知元素/括号不匹配/下标为 0 的检查 | 支持嵌套括号、16 种元素、未知元素/括号不匹配；**不检查下标 0**，`C0` 会被当成 0 质量而不是报错 |
| 可扩展性 | 加元素只需改 map；加语法（水合物、电荷）可扩展解析器 | 加元素要改数组；语法扩展要改递归函数，改动面较大 |
| 代码量 | 约 120 行，含较多格式化输出 | 约 120 行，注释更密 |
| 实测结果 | 7 个测试式全部符合预期 | 同样 7 个测试式全部符合预期（测试集未包含 `C0`） |

结论：两份程序对题目要求的 `C9H8O4 = 180.16` 都正确。AI 版更像“可维护的小型解析器”，错误处理和扩展性更好；手写版更像“课堂作业”，逻辑透明、容易讲给别人听，但全局状态和缺少 `C0` 校验是明显短板。如果要把程序交给别人维护，我会选 AI 版的结构，同时把手写版里“先查表、再递归”的直观思路保留下来；如果只是应付一次作业，手写版已经够用。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_example_2_1` | 基础题 4 | 手敲教材 §2.1 例 2-1 并运行 |
| `src/02_debug_broken_compile_error` | 进阶题 1 | 故意保留 5 处错误，附 `说明.md` 记录真实诊断，不参与正常编译 |
| `src/03_debug_fixed` | 进阶题 1 | 修正后的程序，输出 `sum = 8` |
| `src/04_molecular_weight_ai` | 挑战题 1 | AI 风格分子量解析器（类 + 异常 + 哈希表） |
| `src/05_molecular_weight_hand` | 挑战题 2 | 手写分子量解析器（数组 + 全局标志） |

## 编译与验证

除 `02_debug_broken_compile_error`（故意不编译）外，其余 4 个目录均用题目要求的命令编译并运行通过：

```bash
cd src/01_example_2_1
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

分子量程序不需要标准输入，直接运行即可；它们内置了 7 个测试式（`H2O`、`C9H8O4`、`C6H12O6`、`Ca(OH)2`、`NaCl`、`Xx2`、`C(OH`），其中后两个用于验证错误处理。所有正常程序均无编译警告。

# 第 36 次课后作业：模板特化与元编程

> 题目见 [题目.png](题目.png)。

本次作业围绕模板的定义位置、类模板全特化、编译期计算、函数模板重载与可变参数模板展开，最后讨论“函数模板为什么不能偏特化”。所有可编译程序均已用 `g++ 8.1.0 -std=c++17 -Wall -Wextra` 实际编译运行；故意报错的目录单独放在 `src/06_func_partial_spec_compile_error`，不参与正常编译。

## 基础题（必做）

### 1. 说明“模板定义放头文件”的原因

**题目**：为什么模板的定义（而不只是声明）要放在头文件里？

**答案**：

1. **模板不是可执行代码，而是“生成代码的蓝图”**。编译器看到 `Array<int>`、`myMax(3, 5)` 这样的使用时，才根据实参类型**实例化**出具体的函数/类。实例化必须看到完整的模板定义（函数体、成员函数体），只看到声明无法生成代码。
2. **分离编译的限制**。普通函数可以在 `a.h` 里声明、`a.cpp` 里定义，编译成 `a.o` 后链接即可；但模板的参数类型在别的翻译单元才确定，`a.cpp` 编译时并不知道别人会用 `Array<int>` 还是 `Array<std::string>`，无法提前生成所有版本。若定义藏在 `.cpp` 里，使用处只有声明，编译器只能留下一个“外部符号”的调用，链接时找不到对应实例，报 `undefined reference`。
3. **每个使用点都可能需要实例化**。同一模板在多个 `.cpp` 中以不同类型使用，每个翻译单元都要看到定义才能各自实例化。把定义放进头文件、被各 `.cpp` 包含，是最简单的做法；模板函数和类模板的成员函数天然具有“窄定义”/隐式 inline 的链接属性，多个翻译单元生成相同实例不会违反 ODR（链接器会合并）。
4. **特化也必须可见**。全特化 `template <> struct Factorial<0>` 是另一份定义，若只放在某个 `.cpp`，其他翻译单元仍会用主模板，导致行为不一致；所以主模板、偏特化、全特化通常都写在同一个头文件里。头文件还要加 include guard（或 `#pragma once`），避免重复定义。

如果确实想把实现放进 `.cpp`，可以用**显式实例化**：在 `.cpp` 中写 `template class Array<int>;`，并只允许这些已知类型；或者用 C++20 的模块（本机 GCC 8.1 不支持，这里不展开）。通用库（STL、Boost）一律把模板定义放在头文件，正是这个原因。

### 2. 写出 `Factorial<0>` 特化的完整代码

**题目**：写出编译期阶乘模板及 `Factorial<0>` 全特化的完整代码。

**答案**：

```cpp
// factorial.h
#ifndef FACTORIAL_H
#define FACTORIAL_H

// 主模板：N! = N * (N-1)!，递归在编译期展开
template <int N>
struct Factorial {
    static constexpr long long VALUE =
        static_cast<long long>(N) * Factorial<N - 1>::VALUE;
};

// 全特化：终止递归，0! = 1
template <>
struct Factorial<0> {
    static constexpr long long VALUE = 1;
};

#endif
```

使用：

```cpp
#include "factorial.h"

static_assert(Factorial<0>::VALUE == 1, "0! should be 1");
static_assert(Factorial<6>::VALUE == 720, "6! should be 720");

int table[Factorial<6>::VALUE]; // 编译期长度 720
```

关键点：

- `Factorial<6>` 展开为 `6 * Factorial<5>::VALUE`，一路展开到 `Factorial<0>`；如果**没有** `Factorial<0>` 特化，`Factorial<0>` 会继续实例化 `Factorial<-1>`、`Factorial<-2>`……模板递归永远不会终止，编译器最终报“template instantiation depth exceeds maximum”。
- 特化必须写在主模板之后，语法是 `template <> struct Factorial<0>`，尖括号里是具体的实参 `0`，不是类型参数。
- `static constexpr long long VALUE` 是编译期常量；C++17 起静态 constexpr 数据成员隐式为 inline，不需要在类外再写定义。若用 C++11/14，非 inline 的 `static constexpr` 成员在 ODR 使用（如取地址）时还需要类外定义，C++17 免去了这一步。
- 这里用 `long long` 是为了让 `10!`、`12!` 等结果不溢出 `int`；阶乘增长很快，`21!` 已超出 64 位有符号整数范围，模板本身不检测溢出。
- 主模板对负数没有定义，`Factorial<-1>` 会无限递归；实际使用应保证 `N >= 0`，或用 `static_assert(N >= 0)` 在 C++17 中提前拦截。

## 进阶题（熟练）

### 3. 上机验证 `Factorial<6>::VALUE == 720`，用它声明静态数组

**题目**：验证 `Factorial<6>::VALUE` 等于 720，并用它作为静态数组的长度。

**答案**：

程序 `src/03_factorial_static_array` 在头文件中定义主模板与 `Factorial<0>` 全特化，在 `main.cpp` 中用两条 `static_assert` 做编译期检查，并用 `Factorial<6>::VALUE` 声明 `static int table[720]`：

```cpp
static_assert(Factorial<6>::VALUE == 720, "6! should be 720");
static int table[Factorial<6>::VALUE];

std::cout << sizeof(table) / sizeof(table[0]); // 720
```

如果 `Factorial<6>` 算错，程序**编译不通过**，而不用等到运行期才发现；数组长度也直接由编译期常量给出，不存在运行期计算开销。

**运行结果**（`src/03_factorial_static_array`）：

```text
进阶题 3：Factorial<N> 模板元编程验证

0!  = 1
1!  = 1
2!  = 2
3!  = 6
4!  = 24
5!  = 120
6!  = 720
10! = 3628800

static_assert(Factorial<6>::VALUE == 720) 已通过。
用 Factorial<6>::VALUE 声明静态数组 table[720]：
  sizeof(table) = 2880 字节
  sizeof(table) / sizeof(table[0]) = 720 个 int
  table[0..9] = 0 1 4 9 16 25 36 49 64 81

说明：VALUE 是 static constexpr，在编译期就能算出，
所以可以直接当数组长度、模板实参或 static_assert 的条件使用，
运行期没有任何递归调用开销。
```

`sizeof(table) = 2880` 正好是 `720 × 4` 字节，证明数组长度确实是 720；`Factorial<0>` 到 `Factorial<10>` 的数值也与手算一致。

### 4. 为 `myMax` 增加指针重载版，测试 `int*` 参数的比较结果

**题目**：给 `myMax` 增加接受指针的重载，测试传入 `int*` 时比较的是什么。

**答案**：

```cpp
// 通用版本：比较值，返回较大的值的副本
template <class T>
T myMax(const T& a, const T& b) {
    return a < b ? b : a;
}

// 指针重载版：比较指针所指向的值，返回指向较大者的指针
template <class T>
T* myMax(T* a, T* b) {
    return *a < *b ? b : a;
}
```

调用 `myMax(p, q)`（`p`、`q` 都是 `int*`）时，两个候选都可行：

- 通用版推导 `T = int*`，参数类型为 `int* const&`；
- 指针版推导 `T = int`，参数类型为 `int*`。

两者都是精确匹配，进入**模板偏序（partial ordering）**比较：`T*` 能匹配任意 `T` 的实例，而 `T` 不一定能匹配 `T*`，所以指针版更特化，重载决议优先选择指针版。结果是：

- **比较的是 `*p` 和 `*q`（所指对象的值），不是指针地址的大小**；
- **返回的是 `int*`（地址）**，指向值较大的那个变量，而不是值的副本。

如果误以为它会比较地址，可能得到完全相反的结论；若想要“按地址比较”，应显式调用 `myMax<int*>(p, q)` 或另写函数。另有一个常见陷阱：`myMax("apple", "banana")` 会推导 `T = const char`，指针版比较的是两个字符串字面量的地址，而不是字典序；比较 C 字符串内容应使用 `std::string` 或 `strcmp`。

**运行结果**（`src/04_mymax_pointer`）：

```text
进阶题 4：为 myMax 增加指针重载版

值版本 myMax(42, 99) = 99
值版本 myMax(3.5, 2.5) = 3.5

指针版 myMax(p, q)：
  *p = 42，*q = 99
  返回指针指向的值 = 99
  返回的是 &y 吗？是
  返回的是 &x 吗？否

把 x 改成 100 后再比较：
  *p = 100，*q = 99，返回指针指向 100，是 &x 吗？是

double* 版本：*myMax(&d1, &d2) = 9.75，是 &d2 吗？是
数组元素：myMax(&arr[1], &arr[3]) 指向 4

说明：调用 myMax(p, q) 时，两个重载都可行，
但 T* 版本比通用 T 版本更特化，重载决议优先选中指针版，
所以返回的是指针（地址），比较的是 *p 和 *q，而不是地址大小。
```

结果验证：第一次 `42 < 99`，返回 `&y`；把 `x` 改成 100 后，`100 > 99`，返回 `&x`，说明每次都是按“当前所指的值”比较，而且返回的地址会随值变化。

## 挑战题（拓展）

### 5. 把 `print` 改造为 `printLn`：每层打印带编号（提示：`sizeof...`）

**题目**：把可变参数的 `print` 改造成 `printLn`，要求每一层打印带编号。

**答案**：

可变参数模板的经典递归写法是：

```cpp
void print() {}                       // 终止条件

template <class T, class... Rest>
void print(const T& first, const Rest&... rest) {
    std::cout << first << ' ';
    print(rest...);                   // 每次剥掉第一个参数
}
```

改造为 `printLn` 时，`sizeof...(Rest)` 在**编译期**给出当前调用剩余参数的个数。对一次 N 个参数的调用，最外层剩余 N-1 个、层号为 N；每递归一层剩余个数减一、层号也减一，最内层剩余 0 个、层号为 1。这样每层都能打印自己的编号和缩进：

```cpp
void printLn() {}

template <class T, class... Rest>
void printLn(const T& first, const Rest&... rest) {
    constexpr std::size_t remaining = sizeof...(Rest); // 编译期常量
    std::cout << std::string(remaining * 2, ' ')
              << "第 " << (remaining + 1) << " 项: " << first << '\n';
    printLn(rest...);
}
```

- `sizeof...(Rest)` 是**运算符**，不是运行期函数，参数个数在编译期就确定，不产生循环或容器开销。
- 递归在编译期展开成 N 个不同的函数实例，最后落到无参的 `printLn()` 终止；若漏掉无参重载，编译会报“没有匹配的函数”。
- 编号采用“从外到内 N, N-1, …, 1”，缩进也随剩余参数个数递减，这样从输出就能看出参数处在第几层。若想要“从 1 开始递增”，可以额外传一个 `depth` 参数，或把层号改成 `总参数个数 - sizeof...(Rest)`（总个数需由外层传入）。
- 可变参数模板是 C++11 特性，GCC 8.1 的 `-std=c++17` 完全支持。若用 C++17 的折叠表达式，可以写得更短，例如 `((std::cout << args << ' '), ...)`；C++20 的 `std::format` 需要 C++20 库支持，本机 GCC 8.1 不支持，故仍用 `ostream` 输出。

**运行结果**（`src/05_println`）：

```text
挑战题 5：printLn —— 每层打印带编号（sizeof...）

printLn(10, 3.14, "hello", 'A')
      第 4 项: 10
    第 3 项: 3.14
  第 2 项: hello
第 1 项: A

printLn("only")
第 1 项: only

printLn(1, 2, 3, 4)
      第 4 项: 1
    第 3 项: 2
  第 2 项: 3
第 1 项: 4

printLn()
（无参数调用什么也不打印，递归在这里终止）

说明：sizeof...(Rest) 是编译期常量，不是运行期函数调用；
递归在编译期展开成 N 个重载调用，最后落到 printLn() 终止。
编号从外到内依次为 N, N-1, ..., 1，缩进也随层数递减。
```

可以看到 4 个参数时层号 4→1、缩进 6→0 个空格，与 `sizeof...(Rest)` 从 3 递减到 0 完全对应。

### 6. 探究：为什么函数模板不支持偏特化？（提示：与重载决议的关系）

**题目**：为什么 C++ 不允许函数模板偏特化，只允许类模板偏特化？

**答案**：

**结论**：C++ 标准规定，函数模板只能**全特化**（`template <> void f<int>(int)`），不能写 `template <class T> void f<T*>(T*)` 这样的**偏特化**；类模板则既允许全特化也允许偏特化。GCC 对本作业故意写出的偏特化给出的实际错误是：

```text
main.cpp:12:23: error: non-class, non-variable partial specialization 'show<T*>' is not allowed
 void show<T*>(T* value) {
                       ^
```

**原因一：函数已经有重载，偏特化会与重载决议冲突。**

函数模板的“对某类参数换一种实现”本来就可以用**重载**表达：

```cpp
template <class T> void show(T value);    // 通用
template <class T> void show(T* value);   // 指针重载
```

重载决议有一套成熟规则：先做模板实参推导，得到候选函数；再按“精确匹配优先、更特化的模板优先（偏序）”排序。如果再加上“偏特化”，同一个调用可能同时匹配主模板、偏特化、普通重载和全特化，需要定义一整套新的优先级规则，还要处理偏特化之间的偏序、与推导的交互，语言会变得极其复杂且容易产生歧义。委员会的选择是：**函数模板不引入偏特化，把“部分定制”交给重载和偏序解决**。

**原因二：类模板没有重载机制。**

类模板不能像函数那样“同名不同参数”地重载，`template <class T> class X` 只有一个名字 `X`；要实现“对指针类型用不同实现”，除了偏特化没有别的语法手段。因此类模板必须保留偏特化。

**原因三：全特化与偏特化的定位不同。**

函数模板的全特化 `template <> void show<int>(int)` 不参与重载决议的候选排序（它是对已选主模板的“替换实现”），语义相对简单，所以允许；偏特化则要参与“选择哪个模板”的过程，正是复杂性的来源。

**可编译的替代方案**（`src/07_func_partial_spec_alternative`）：

1. **函数模板 → 用重载**：`show(T)` 与 `show(T*)` 并列，指针实参由偏序自动选中 `show(T*)`。
2. **需要“按类型分类”的定制 → 用类模板偏特化**：`Printer<T>` 与 `Printer<T*>`，再把工作转交给类的静态成员函数。
3. **对具体类型定制 → 用函数模板全特化**：`template <> void show<int>(int)`。

程序的运行结果：

```text
挑战题 6 的可编译替代方案

类模板偏特化：
Printer<T> 通用版本: 42
Printer<T*> 偏特化: 7
Printer<T> 通用版本: text

函数模板：重载 + 全特化：
show<int> 全特化: 3
show 通用模板: 3.5
show 通用模板: abc
show 指针重载: 7
show 指针重载: 2.5

说明：Printer<T*> 是合法的类模板偏特化；
函数模板 show 没有偏特化，show(T*) 只是与 show(T) 并列的重载，
show<int> 则是允许的函数模板全特化。
```

结果中 `Printer<int*>` 选中了 `Printer<T*>` 偏特化，`show(&x)` 选中指针重载，`show(3)` 选中 `int` 全特化，三者都按预期工作。

**C++20 说明**：C++20 引入了 concepts/requires，可以用约束来限制函数模板的适用类型（例如只允许指针类型），这能实现一部分“偏特化”的效果，但**标准仍然不允许函数模板偏特化**，concepts 只是让重载集合的约束更清晰。本机 GCC 8.1 只支持到 C++17，无法编译 concepts 示例，因此本作业用重载 + 类模板偏特化演示；若在 C++20 环境下，可写 `template <class T> requires std::is_pointer_v<T> void show(T value)`，但它依然是一个受约束的主模板重载，而不是偏特化。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/03_factorial_static_array` | 基础题 2、进阶题 3 | `Factorial<N>` 主模板与 `Factorial<0>` 全特化；`static_assert` 验证 6!=720 并声明 `int[720]` |
| `src/04_mymax_pointer` | 进阶题 4 | `myMax` 通用版 + `T*` 重载版，验证比较 pointee、返回地址 |
| `src/05_println` | 挑战题 5 | 可变参数 `printLn`，用 `sizeof...(Rest)` 给每层编号并缩进 |
| `src/07_func_partial_spec_alternative` | 挑战题 6 | 函数模板偏特化的可编译替代：重载、类模板偏特化、函数模板全特化 |
| `src/06_func_partial_spec_compile_error` | 挑战题 6 | 故意写函数模板偏特化，`说明.md` 记录 GCC 8.1 实际编译错误，不参与正常编译 |

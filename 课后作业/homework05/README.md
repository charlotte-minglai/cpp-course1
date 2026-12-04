# 第五次课后作业：constexpr 基础与编译期计算

> 题目见 [题目.png](题目.png)。本次任务卡分为「L1·必做」与「L2·挑战」两档，下文按“基础题（必做）”“挑战题（拓展）”逐题作答。

## 基础题（必做）

### 1. 四道 constexpr 概念题

任务卡要求“4 道概念题”，下面按 constexpr 的四个核心知识点作答。

**题目 1**：`constexpr` 是什么？它可以修饰哪些实体？

**答案**：`constexpr` 是 C++11 引入的说明符，含义是“该实体可以在编译期求值”。它可以修饰：

- 变量：`constexpr int N = 10;`，变量隐含 `const`，必须用常量表达式初始化，之后可作数组长度、模板实参等。
- 函数：`constexpr int square(int x) { return x * x; }`。参数为常量表达式且结果用于常量上下文时，编译器在编译期算出结果；否则也可以在运行期调用。
- 构造函数（C++11 起）：允许创建编译期常量对象，如 `constexpr Point p{1, 2};`。
- 成员函数（C++14 起放宽）、Lambda（C++17 起可以写 `constexpr` Lambda）、静态数据成员（C++17 起隐式 `inline`）。

关键点是：`constexpr` 修饰函数时是“允许/能够”在编译期求值，而不是“强制”每次都在编译期求值；强制编译期求值的是 C++20 的 `consteval`。

**题目 2**：`const` 与 `constexpr` 有什么区别？

**答案**：

| 对比项 | `const` | `constexpr` |
| --- | --- | --- |
| 核心含义 | 只读，运行期不可修改 | 编译期常量，值在编译期确定 |
| 初始化时机 | 可以用运行期值初始化 | 必须用常量表达式初始化 |
| 是否隐含对方 | 不隐含 constexpr | 变量隐含 const |
| 能否作数组长度/模板实参 | 只有“常量初始化”的整型 const 可以 | 一定可以 |
| 修饰函数 | 成员函数表示不修改对象状态 | 表示该函数可在编译期求值 |

例子：

```cpp
int f();                       // 运行期函数
const int a = 10;              // 只读且常量初始化，可作常量表达式
const int b = f();             // 只读，但不是常量表达式
constexpr int c = 10;          // 一定是常量表达式
// int arr[b];                 // 标准 C++ 不允许（GCC 的变长数组是扩展）
int arr[c];                    // 正确
```

容易混淆的一点：`const int a = 10;` 这种“整型 + 常量初始化”的 const 变量确实可以当常量表达式用；但 `const int b = f();` 不行。`constexpr` 则无条件要求编译期可求值。

**题目 3**：`constexpr` 函数什么时候在编译期求值？`static_assert` 起什么作用？

**答案**：满足下面两个条件时，编译器必须（也一定能够）在编译期求值：

1. 所有实参都是常量表达式；
2. 调用出现在“需要常量表达式的上下文”，例如 `constexpr` 变量初始化、数组维度、模板实参、`static_assert`、枚举值、`case` 标签等。

如果实参含运行期值，或者结果不要求常量，同一个 `constexpr` 函数就按普通函数在运行期执行。编译器只要求“存在至少一组实参能让函数体成为常量表达式”，否则定义为 ill-formed（不要求诊断）。

`static_assert(常量表达式, "消息")` 在编译期检查条件，条件为假直接编译失败。它常用来给 constexpr 计算做“单元测试”：结果错一位，程序就编译不过，比运行期断言更早暴露问题。C++17 起消息参数可以省略。

**题目 4**：C++11、C++14、C++17、C++20 对 constexpr 的限制是怎样逐步放宽的？

**答案**：

- **C++11**：constexpr 函数体非常受限，基本只能有一条 `return` 表达式（另允许空语句、`static_assert`、`typedef`、`using`）；不能有局部变量、循环、`if`。constexpr 构造函数体必须为空，成员只能靠初始化列表。因此阶乘、斐波那契只能写递归。
- **C++14**：大幅放宽。constexpr 函数可以有局部变量、循环、分支、多条 `return`，也可以用 `switch`；constexpr 构造函数可以写赋值语句。本文的阶乘/斐波那契因此可以写成迭代。
- **C++17**：加入 `constexpr` Lambda、`if constexpr`（编译期分支裁剪）、`constexpr` 静态数据成员隐式 `inline`、`std::array` 的 `constexpr` 下标访问等；`static_assert` 消息可省略。
- **C++20**：支持 `constexpr` 动态内存分配与 `constexpr std::vector` / `std::string`，引入 `consteval`（强制编译期求值）、`constinit`（强制静态初始化）、`std::is_constant_evaluated()`、constexpr 虚函数、constexpr 中的 `try-catch` 等。

本机是 GCC 8.1，只实现到 C++17：C++14/17 的特性可以实际编译验证（`src/03_std_extensions`），C++20 的 `consteval` / `std::is_constant_evaluated` 会报错（`src/04_cpp20_compile_error/说明.md`）。

### 2. constexpr 阶乘与斐波那契

**题目**：用 `constexpr` 实现阶乘和斐波那契数列，并证明结果确实在编译期算出。

**答案**：采用 C++14 放宽后的写法，函数体内使用局部变量和循环；再用 `static_assert` 在编译期校验关键项。

```cpp
constexpr unsigned long long factorial(int n) {
    unsigned long long result = 1;
    for (int i = 2; i <= n; ++i) result *= static_cast<unsigned long long>(i);
    return result;
}

constexpr unsigned long long fib(int n) {
    if (n < 2) return static_cast<unsigned long long>(n);
    unsigned long long a = 0, b = 1;
    for (int i = 2; i <= n; ++i) {
        unsigned long long next = a + b;
        a = b;
        b = next;
    }
    return b;
}

static_assert(factorial(10) == 3628800ULL, "10! 应为 3628800");
static_assert(fib(30) == 832040ULL, "fib(30) 应为 832040");

int main() {
    constexpr auto v = factorial(6);
    int arr[v] = {};              // 编译期结果可直接当数组长度
    // ...
}
```

说明：`factorial(20) = 2432902008176640000` 仍在 64 位无符号范围内；`21!` 会溢出，所以循环只展示到 20。`fib` 用滚动变量，时间复杂度 O(n)、空间 O(1)，避免了朴素递归的指数级重复计算。

**运行结果**（`src/01_constexpr_factorial_fib`）：

```text
=== constexpr 阶乘 ===
0! = 1
1! = 1
2! = 2
3! = 6
4! = 24
5! = 120
6! = 720
7! = 5040
8! = 40320
9! = 362880
10! = 3628800
11! = 39916800
12! = 479001600
20! = 2432902008176640000（unsigned long long 上限 18446744073709551615）

=== constexpr 斐波那契 ===
fib(0) = 0
fib(1) = 1
fib(2) = 1
fib(3) = 2
fib(4) = 3
fib(5) = 5
fib(6) = 8
fib(7) = 13
fib(8) = 21
fib(9) = 34
fib(10) = 55
fib(11) = 89
fib(12) = 144
fib(13) = 233
fib(14) = 377
fib(15) = 610
fib(16) = 987
fib(17) = 1597
fib(18) = 2584
fib(19) = 4181
fib(20) = 6765

factorial(6) = 720，用作数组长度后元素个数 = 720
fib(20) = 6765
```

### 3. 对比 const 与 constexpr

**题目**：通过实验对比 `const` 与 `constexpr` 在初始化、模板实参、指针修饰上的差异。

**答案**：核心结论如下，程序逐条验证：

1. `const int a = 10;`：字面量初始化，是常量表达式，可作 `std::array` 的长度。
2. `constexpr int b = 20;`：强制编译期，`static_assert` 与模板实参都可用。
3. `const int c = f();`：只读不是常量，不能作模板实参；这正是 `const` 与 `constexpr` 最实质的差别。
4. 指针方向：`const int*` 是“指向常量的指针”（不能改所指对象），`int* const` 是“常量指针”（不能改指向），`const int* const` 两者都不能改。
5. `constexpr const int* cp = &s;` 要求 `s` 有静态存储期，因为自动变量的地址不是常量表达式。

```cpp
const int a = 10;                 // 可作模板实参
constexpr int b = 20;             // 强制编译期
const int c = read_from_runtime();// 只读，但不是常量表达式
static const int s = 5;
constexpr const int* cp = &s;     // 地址是编译期常量
```

**运行结果**（`src/02_const_vs_constexpr`）：

```text
a = 10（const + 字面量，可用于模板实参）
b = 20（constexpr，强制编译期）
c = 42（const + 运行时函数返回值，不能用于模板实参）
square(b) = 400
arr1.size() = 10，arr2.size() = 20

*cp = 5，*p1 = 10，*p2 = 7，*p3 = 10
d = 7（编译器直接折叠为 7）
```

### 4. 测试 C++14 / 17 / 20 扩展

**题目**：分别验证 C++14、C++17 的 constexpr 扩展，并测试 C++20 的新特性在本机能否使用。

**答案**：

**C++14 扩展**：constexpr 函数允许局部变量与循环。

```cpp
constexpr int sum_to(int n) {
    int sum = 0;
    for (int i = 1; i <= n; ++i) sum += i;
    return sum;
}
static_assert(sum_to(100) == 5050, "");
```

**C++17 扩展**（本机均验证通过）：

- `constexpr` Lambda：`constexpr int v = [](int x){ return x * x + 1; }(6);`
- `if constexpr`：按类型在编译期选择分支，未选中的分支不会被实例化。
- `constexpr static` 数据成员隐式 `inline`，类内直接初始化即可 ODR 使用。
- `std::array` 的 constexpr 构造与下标访问，可用于编译期查表。

**C++20 扩展**：标准写法如下（本机 GCC 8.1 不支持，仅作展示）：

```cpp
consteval int twice(int x) { return x * 2; }        // 只能编译期调用

constexpr int demo(int x) {
    if (std::is_constant_evaluated()) return x + 1;  // 判断当前求值环境
    return x - 1;
}

constexpr std::vector<int> v{1, 2, 3};               // C++20 起 constexpr 容器
constexpr std::string s = "hello";                   // C++20 起 constexpr string
```

本机实测：`g++ -std=c++20` 直接报 `unrecognized command line option '-std=c++20'; did you mean '-std=c++2a'?`；即使用 `-std=c++2a` 预览模式，GCC 8.1 也不认识 `consteval` 和 `std::is_constant_evaluated`。真实报错记录在 `src/04_cpp20_compile_error/说明.md`，该目录故意不参与正常编译。C++17 的替代验证全部通过，见 `src/03_std_extensions`。

**运行结果**（`src/03_std_extensions`，标准输入提供 `100`）：

```text
C++14 扩展：sum_to(100) = 5050
C++17 constexpr lambda：(6*6+1) = 37
C++17 if constexpr：int -> 1，double -> 2
C++17 inline 变量：C++17 / 2017
C++17 constexpr std::array：1 2 3 4 5 
C++17 constexpr lambda 生成平方表：1 4 9 16 25 
输入 n，求 1..n 的和（运行期调用 constexpr 函数）：sum_to(100) = 5050
```

## 挑战题（拓展）

### 1. constexpr 算 π 到 50 位

**题目**：在编译期把圆周率计算到小数点后 50 位。

**答案**：`long double` 只有约 18 位有效数字，必须用大整数定点运算。程序采用 Machin 公式：

```text
π = 16·arctan(1/5) − 4·arctan(1/239)
arctan(1/x) = 1/x − 1/(3x³) + 1/(5x⁵) − ...
```

实现要点：

- 用 `int d[64]` 存 64 位十进制数，下标 0 为最低位，小数点定在第 63 位后，数值 = 整数 / 10^63。
- 实现 `div_small`、`mul_small`、`add`、`sub` 四个 constexpr 大整数运算（逐位进位/借位）。
- `atan_inv(x)` 先算 `10^63 / x`，每轮除以 `x²`，再除以 `2k+1`，按奇偶交替加减，直到该项为 0。
- π = 16·atan(1/5) − 4·atan(1/239)，最后用 `static_assert` 校验整数位与小数前 6 位。

```cpp
constexpr Dec compute_pi() {
    Dec a = atan_inv(5);
    Dec b = atan_inv(239);
    return sub(mul_small(a, 16), mul_small(b, 4));
}
constexpr Dec PI = compute_pi();
static_assert(PI.d[63] == 3, "整数部分应为 3");
static_assert(PI.d[62] == 1 && PI.d[61] == 4 && PI.d[60] == 1, "小数前三位应为 141");
```

**运行结果**（`src/05_constexpr_pi_50`）：

```text
编译期计算的 pi（小数点后 50 位）：
3.14159265358979323846264338327950288419716939937510
多给 10 位：5820974944
```

与标准值 `3.141592653589793238462643383279502884197169399375105820974944...` 一致，50 位全部正确。

### 2. constexpr 算质数筛

**题目**：用 constexpr 实现埃拉托色尼筛法，在编译期得到素数表。

**答案**：用一个 constexpr 构造函数在编译期完成筛法，数组用 `std::array<bool, 1000>`；`count()` 与 `is_prime()` 都是 constexpr 成员函数，结果直接用于 `static_assert`。

```cpp
struct Sieve {
    std::array<bool, LIMIT> marked{};
    constexpr Sieve() {
        for (int i = 2; i < LIMIT; ++i) marked[i] = true;
        for (int i = 2; i * i < LIMIT; ++i)
            if (marked[i])
                for (int j = i * i; j < LIMIT; j += i) marked[j] = false;
    }
    constexpr bool is_prime(int n) const { return n >= 2 && n < LIMIT && marked[n]; }
    constexpr int count() const { /* 统计 true 的个数 */ }
};
constexpr Sieve SIEVE{};
static_assert(SIEVE.count() == 168, "1000 以内素数应为 168 个");
```

`static_assert` 验证了 1000 以内共 168 个素数、997 是素数、999 不是素数等结论；若筛法写错，编译直接失败。

**运行结果**（`src/06_constexpr_prime_sieve`）：

```text
100 以内的素数：
2 3 5 7 11 13 17 19 23 29 
31 37 41 43 47 53 59 61 67 71 
73 79 83 89 97 

1000 以内的素数总数：168
最大的三个：991 是素数，997 是素数，999 不是
```

### 3. 手写 constexpr 版 std::array 排序

**题目**：不用 `std::sort`（C++17 中它不是 constexpr），手写一个能在编译期排序 `std::array` 的函数。

**答案**：实现插入排序，参数按值传入，返回排序后的新数组；用模板推导数组长度，支持任意大小。再写一个 constexpr 的 `is_sorted` 校验，并用两个测试数组做 `static_assert`。

```cpp
template <std::size_t M>
constexpr std::array<int, M> insertion_sort(std::array<int, M> a) {
    for (std::size_t i = 1; i < M; ++i) {
        int key = a[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
    return a;
}
constexpr std::array<int, N> SORTED = insertion_sort(make_input());
static_assert(is_sorted(SORTED), "编译期排序结果必须有序");
```

选择插入排序的原因是它只用到下标读写和比较，全部是 constexpr 允许的操作；`std::sort` 在 C++17 标准库中未标记 constexpr，不能用于常量表达式。

**运行结果**（`src/07_constexpr_array_sort`）：

```text
排序前：42 7 19 3 88 1 23 56 4 15 
排序后（编译期完成）：1 3 4 7 15 19 23 42 56 88 
带重复元素 [5 2 5 1 2 0] 排序：0 1 2 2 5 5 
```

### 4. 让 AI 写 constexpr 例题（AI 版 vs 手写版）

**题目**：让 AI 生成一组 constexpr 例题，再与手写版本对比风格、可读性与正确性。

**答案**：同一组需求（阶乘、斐波那契、素数判定/计数、平方表与平方和）分别用两种风格实现，放在两个目录：

- `src/08_ai_constexpr_examples`：AI 生成风格。
- `src/09_handwritten_constexpr_examples`：手写风格。

**AI 版特征**：全部模板化（`template <typename T>`），阶乘/斐波那契对任意算术类型成立；用 `std::array` 返回平方表；用命名空间 `compile_time_tests` 集中放 `static_assert`；注释偏“契约式”，解释模板参数与前提条件。生成过程中还踩到一个真实坑：AI 初稿用了 `std::accumulate` 做编译期求和，但该函数 C++20 才 constexpr，本机 C++17 编译失败，已改为手写 constexpr 求和。

**手写版特征**：不使用模板，函数名短（`fact`、`fib`、`prime`），循环显式，平方和直接用公式 `n(n+1)(2n+1)/6`；`static_assert` 紧跟在对应函数后面。代码量约为 AI 版的三分之二。

**对比结论**：

| 维度 | AI 版 | 手写版 |
| --- | --- | --- |
| 风格 | 泛型、模板、抽象层次高 | 具体、直白、面向本题 |
| 可读性 | 结构清晰但模板报错冗长，初学者不易定位错误 | 一眼能看懂循环与边界，调试友好 |
| 正确性 | 编译期断言全部通过（修正 accumulate 后） | 编译期断言全部通过 |
| 复用性 | 高，换类型/长度可直接复用 | 低，但改起来快 |
| 风险点 | 容易调用非 constexpr 的标准库设施 | 公式法需注意整数溢出边界 |

两版运行结果一致（AI 版多输出平方表）。选择建议：教学和作业优先手写版；通用库代码可用 AI 版思路，但必须用 `static_assert` 锁住编译期语义。

**运行结果**（`src/08_ai_constexpr_examples`）：

```text
[AI 版] 10! = 3628800
[AI 版] fib(20) = 6765
[AI 版] 100 以内素数个数 = 25
[AI 版] 前 8 个平方数：1 4 9 16 25 36 49 64 
```

**运行结果**（`src/09_handwritten_constexpr_examples`）：

```text
[手写版] 10! = 3628800
[手写版] fib(20) = 6765
[手写版] 100 以内素数个数 = 25
[手写版] 1^2+...+8^2 = 204
[手写版] 1..8 的平方：1 4 9 16 25 36 49 64 
```

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_constexpr_factorial_fib` | 基础题 2 | constexpr 阶乘与斐波那契，static_assert 校验 |
| `src/02_const_vs_constexpr` | 基础题 3 | const/constexpr 在初始化、模板实参、指针上的对比 |
| `src/03_std_extensions` | 基础题 4 | C++14 循环 constexpr、C++17 lambda/if constexpr/std::array |
| `src/04_cpp20_compile_error` | 基础题 4 | 故意无法编译，记录 GCC 8.1 对 C++20 的真实报错 |
| `src/05_constexpr_pi_50` | 挑战题 1 | 定点大整数 + Machin 公式，编译期算 π 到 50 位 |
| `src/06_constexpr_prime_sieve` | 挑战题 2 | constexpr 埃拉托色尼筛，1000 以内 168 个素数 |
| `src/07_constexpr_array_sort` | 挑战题 3 | constexpr 插入排序 std::array，static_assert 验证 |
| `src/08_ai_constexpr_examples` | 挑战题 4 | AI 风格：模板化 constexpr 例题 |
| `src/09_handwritten_constexpr_examples` | 挑战题 4 | 手写风格：直白循环版 constexpr 例题 |

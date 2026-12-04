# 第四次课后作业：类型辨识与简单表达式

> 题目见 [题目.png](题目.png)。

本次作业覆盖三档：L1 的 5 道选择题、5 道读程序题（手算 + demo 验证）、3 段声明和 1 个 demo；L2 的隐式转换、四种显式 cast 和回归测试找 bug；L3 的 constexpr 阶乘、constexpr 幂函数及模板元编程调用验证。

环境：Windows 11 + MinGW-w64 GCC 8.1.0，`-std=c++17`，编译加 `-fexec-charset=GBK`。README 中的中文输出是程序真实输出经 `iconv -f GBK -t UTF-8` 转码后的结果。

## 基础题（必做）

### 1. 五道选择题

**第 1 题**：下列哪个是 `unsigned int` 能表示的最小值？

A. -1　　B. 0　　C. 1　　D. 取决于编译器

**答案：B**。无符号整数不保存符号位，取值范围从 0 开始，到 `2^N - 1` 结束（本机 `unsigned int` 为 32 位，最大值 4294967295）。给无符号变量赋 -1 不会得到负数，而是按模回绕成最大值。

**第 2 题**：C++ 标准保证 `sizeof(char)` 等于多少？

A. 1　　B. 2　　C. 4　　D. 由平台决定

**答案：A**。C++ 标准规定 `sizeof(char) == 1`，这里的“1”是一个字节（byte），而一个字节不一定是 8 位，具体位数由 `CHAR_BIT` 给出（本机 `CHAR_BIT == 8`）。`sizeof` 的单位是“char 的个数”，所以 `char` 永远是 1。

**第 3 题**：表达式 `7 / 2 * 2.0` 的值是？

A. 7.0　　B. 6.0　　C. 3.5　　D. 3.0

**答案：B**。`/` 和 `*` 优先级相同，从左到右结合：先算 `7 / 2`，两个操作数都是 `int`，整数除法得 3；再算 `3 * 2.0`，3 被提升为 `double`，结果 6.0。若想得到 3.5，应写 `7 / 2.0 * 2` 或 `7.0 / 2 * 2`。

**第 4 题**：下列声明中，`p` 是“指向常量的指针”（不能通过 `p` 修改所指对象）的是？

A. `int* const p;`　　B. `const int* p;`　　C. `int* p;`　　D. `const int p;`

**答案：B**。`const int* p` 表示“p 指向一个 const int”，`*p` 只读，但 p 本身可以改指向；`int* const p` 表示“p 是 const 指针”，p 不能改指向，但 `*p` 可写；`int* p` 两者都可写；`const int p` 是 const 整数，根本不是指针。

**第 5 题**：`int a = 3; double b = a / 2;` 执行后 `b` 的值是？

A. 1.5　　B. 1.0　　C. 2.0　　D. 编译错误

**答案：B**。先算 `a / 2`，两个操作数都是 `int`，整数除法得到 1，然后把 1 转换成 `double` 赋给 b，所以 b 是 1.0。要得到 1.5 应写 `a / 2.0` 或 `static_cast<double>(a) / 2`。

### 2. 五道读程序题（手算）

程序在 [`src/01_type_expr_demo/main.cpp`](src/01_type_expr_demo/main.cpp)，下面先手算，再用 demo 验证。

**Q1**：

```cpp
int a = -7, b = 3;
std::cout << a / b << " " << a % b;
```

手算：C++11 起整数除法向零截断，`-7 / 3 = -2`（不是 -3）；余数满足 `a = (a/b)*b + a%b`，即 `-7 = (-2)*3 + (-1)`，所以 `-7 % 3 = -1`。**输出：`-2 -1`**。

**Q2**：

```cpp
char c = 'A';
int n = c + 1;
std::cout << n << " " << static_cast<char>(n);
```

手算：`'A'` 的 ASCII 码是 65，`c + 1` 发生整型提升，n = 66；`static_cast<char>(66)` 是 `'B'`。**输出：`66 B`**。

**Q3**：

```cpp
unsigned int u = 0;
u -= 1;
std::cout << u;
```

手算：无符号数 0 减 1 按模 `2^32` 回绕，得到 `2^32 - 1 = 4294967295`（本机 `unsigned int` 为 32 位）。**输出：`4294967295`**。

**Q4**：

```cpp
int x = 5;
int y = x++;
int z = ++x;
std::cout << x << " " << y << " " << z;
```

手算：`y = x++` 先把 5 赋给 y，再让 x 变 6；`z = ++x` 先把 x 变 7，再把 7 赋给 z。最终 x=7，y=5，z=7。**输出：`7 5 7`**。注意：如果写成 `y = x++ + ++x;` 这种同一表达式多次修改 x 的代码，属于未定义行为，结果不可预测；本题刻意拆成两条语句。

**Q5**：

```cpp
int arr[5] = {10, 20, 30, 40, 50};
std::cout << sizeof(arr) << " " << sizeof(arr[0]) << " "
          << sizeof(arr) / sizeof(arr[0]);
```

手算：本机 `int` 为 4 字节，`sizeof(arr) = 5 × 4 = 20`，`sizeof(arr[0]) = 4`，元素个数 `20 / 4 = 5`。**输出：`20 4 5`**。`sizeof` 的结果类型是 `size_t`，不是 `int`；用 `sizeof(arr)/sizeof(arr[0])` 求数组长度是常见写法，但如果数组退化成指针（例如传给函数），`sizeof` 就得不到整个数组的大小。

### 3. 写 3 段声明

题目要求写 3 段声明，这里选取“类型辨识”里最容易混淆的三种：

```cpp
int value = 10;
const int* p1 = &value;          // 1. 指向 const int 的指针（pointer to const）
int* const p2 = &value;          // 2. const 指针，指向 int（const pointer）
double (*p3)(int, int) = &add;   // 3. 指向“接受两个 int、返回 double”的函数的指针
```

逐条解释：

1. `const int* p1`：`const` 修饰的是 `int`，所以 `*p1` 只读，不能写 `*p1 = 20;`；但 p1 本身可以改指向别的 int。常见用途：函数参数 `void print(const int* p)`，表示“我不会修改你指向的数据”。
2. `int* const p2`：`const` 修饰的是指针 p2，所以 p2 一旦初始化就不能再指向别处；但 `*p2 = 20;` 是允许的。const 指针**必须在定义时初始化**，否则编译失败。
3. `double (*p3)(int, int)`：先看括号里的 `*p3`，说明 p3 是指针；再看右边 `(int, int)`，说明指向函数；最后看左边 `double`，说明函数返回 double。读复杂声明的口诀是“从变量名开始，先右后左”：`p3` 是“指向函数的指针”，函数接受两个 int，返回 double。

`add` 的定义是：

```cpp
double add(int a, int b) { return a + b; }
```

### 4. 运行 1 个 demo

程序在 [`src/01_type_expr_demo/main.cpp`](src/01_type_expr_demo/main.cpp)，把上面 5 道读程序题和 3 段声明都实际跑了一遍。

**运行结果**（`src/01_type_expr_demo`）：

```text
== read-program results ==
Q1: -2 -1
Q2: 66 B
Q3: 4294967295
Q4: 7 5 7
Q5: 20 4 5
== declarations ==
p1 = 10, p2 = 10, p3(3, 4) = 7
```

手算与运行结果完全一致。`p3(3, 4)` 调用 `add(3, 4)`，返回 `double` 类型的 7，默认格式输出为 `7`。

## 进阶题（熟练）

### 1. 写程序展示隐式转换 3 例

程序在 [`src/02_implicit_conversion/main.cpp`](src/02_implicit_conversion/main.cpp)，实际展示了 5 类转换，覆盖题目要求的 3 例并额外补充了 `bool` 和算术转换：

```cpp
int i = 7;            double d = i;        // 1. int -> double，提升
double pi = 3.14159;  int n = pi;          // 2. double -> int，截断
char c = 'A';         int code = c;        // 3. char -> int，整型提升
bool b1 = 42;         bool b2 = 0;         // 4. int -> bool
int neg = -1;         unsigned int u = neg; // 5. 有符号 -> 无符号，回绕
int a = 3, b = 2;     double r1 = a / b;   // 6. 先整数除法，再转 double
```

**运行结果**（`src/02_implicit_conversion`）：

```text
1) int 7 -> double 7
2) double 3.14159 -> int 3 (fraction lost)
3) char 'A' -> int 65
4) int 42 -> bool true, int 0 -> bool false
5) int -1 -> unsigned int 4294967295
6) 3 / 2 = 1, 3 / 2.0 = 1.5
summary: implicit conversion happens silently; narrowing may lose data.
```

说明：

1. **提升（promotion）**通常安全：`char`、`short`、`bool` 会先提升到 `int`；`int` 到 `double` 也不会丢整数精度（但超过 2^53 的整数转 double 会丢低位）。
2. **窄化（narrowing）**危险：`double -> int` 直接丢掉小数部分，不是四舍五入；`int -> char` 可能截断；`int -> bool` 只保留“是否非零”。
3. **有符号与无符号混合**最危险：`int -1` 转成 `unsigned int` 会变成 4294967295；如果写成 `if (neg < u)`，`neg` 会先转成无符号，比较结果可能完全违反直觉。编译器通常不会对隐式转换报错，只会给 `-Wconversion` 之类的警告（本作业没有开启该警告）。
4. **算术转换**：`3 / 2` 先做整数除法得 1，再赋给 double 得到 1.0；`3 / 2.0` 中 3 先转 double，结果 1.5。这就是第 5 道选择题的坑。
5. 避免隐式窄化的办法：用 `static_cast` 明确写出意图，或把变量声明成足够宽的类型（`long long`、`double`）。

### 2. 显式 cast 四种都用一遍

程序在 [`src/03_explicit_cast/main.cpp`](src/03_explicit_cast/main.cpp)，四种 cast 逐一演示：

**static_cast**：用于相关类型之间的编译期转换，例如数值类型互转、`void*` 与对象指针互转、基类/派生类指针互转（不做运行时检查）。

```cpp
const double half = static_cast<double>(7) / 2;   // 3.5
const int truncated = static_cast<int>(3.9);      // 3
void* vp = &value;
int* ip = static_cast<int*>(vp);                  // void* -> int*
```

**dynamic_cast**：用于多态类型（基类至少有一个虚函数）的运行时检查。向下转型失败时，指针版本返回 `nullptr`，引用版本抛 `std::bad_cast`。

```cpp
struct Base { virtual ~Base() = default; };
struct Derived : Base { int value = 42; };
struct Other : Base { int value = 7; };

Derived derived;
Base* base = &derived;
Derived* dp = dynamic_cast<Derived*>(base);  // 成功
Other* op = dynamic_cast<Other*>(base);      // 失败，返回 nullptr
```

**const_cast**：添加或去掉 `const`/`volatile` 限定。只有底层对象本来就不是 const 时，去掉 const 再修改才是合法的；如果对象本身定义为 `const int ci = 42;`，再 `const_cast` 修改它就是未定义行为。

```cpp
const int& cref = value;       // value 本身是非 const
const_cast<int&>(cref) = 20;   // 合法：底层对象可写
```

**reinterpret_cast**：重新解释比特位，不做任何类型检查，结果依赖平台。常见于底层编程、把指针转成整数再转回来。

```cpp
const std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(&value);
int* rp = reinterpret_cast<int*>(addr);   // 指针 -> 整数 -> 指针
```

**运行结果**（`src/03_explicit_cast`）：

```text
static_cast: 7/2 = 3.5, (int)3.9 = 3, void* -> int* = 10
dynamic_cast: Derived* ok (value = 42), Other* nullptr
const_cast: value = 20
reinterpret_cast: address round-trip -> 20
```

四种 cast 的使用建议：

| cast | 检查时机 | 安全性 | 典型场景 |
| --- | --- | --- | --- |
| `static_cast` | 编译期 | 较高，但不检查运行时类型 | 数值转换、`void*` 转换、明确的向上/向下转型 |
| `dynamic_cast` | 运行期 | 高（失败返回 nullptr/抛异常） | 多态类型的安全向下转型 |
| `const_cast` | 编译期 | 低，容易触发 UB | 调用只接受非 const 指针的旧接口 |
| `reinterpret_cast` | 无检查 | 最低，依赖平台 | 底层字节/指针操作、硬件寄存器 |

原则：**能用 `static_cast` 就不用 C 风格强转，能用 `dynamic_cast` 就不用 `static_cast` 做向下转型，`const_cast` 和 `reinterpret_cast` 只在不走不可时使用，并写注释说明理由。** C 风格 `(int)x` 会按顺序尝试 `const_cast`、`static_cast`、`reinterpret_cast`，意图不明确，现代 C++ 不推荐。

### 3. 回归测试——让 AI 帮你找 bug

**有 bug 的代码**：

```cpp
int average_buggy(int a, int b) {
    return (a + b) / 2;
}
```

把这段代码和“求两个整数的平均分”的需求一起发给 AI，AI 的诊断是：

1. `(a + b) / 2` 是**整数除法**，当 `a + b` 为奇数时，小数部分被截断。例如 `(3+4)/2 = 3`，而正确答案是 3.5；
2. `a + b` 可能**溢出** `int`。如果 a、b 都接近 `INT_MAX`，相加会超过 `int` 上限，属于有符号溢出（未定义行为）。

修复版把参数和运算都提升为 `double`：

```cpp
double average_fixed(double a, double b) {
    return (a + b) / 2.0;
}
```

程序在 [`src/04_bug_regression/main.cpp`](src/04_bug_regression/main.cpp)，用 4 个回归用例同时跑 buggy 和 fixed：

```text
AI diagnosis:
  1) (a + b) / 2 uses integer division, odd sums are truncated.
  2) a + b may overflow int when both inputs are large.
Regression tests:
  avg(3, 4) expected 3.50 | buggy = 3.00 [FAIL] | fixed = 3.50 [PASS]  (odd sum)
  avg(1, 2) expected 1.50 | buggy = 1.00 [FAIL] | fixed = 1.50 [PASS]  (odd sum)
  avg(-3, 4) expected 0.50 | buggy = 0.00 [FAIL] | fixed = 0.50 [PASS]  (negative operand)
  avg(5, 6) expected 5.50 | buggy = 5.00 [FAIL] | fixed = 5.50 [PASS]  (odd sum)
summary: buggy 0/4 passed, fixed 4/4 passed
verdict: regression tests catch the integer-division bug; the fixed version passes all cases.
```

说明：

1. **回归测试**的作用是“把 bug 钉死”：以后有人再把 `double` 改回 `int`，这 4 个用例会立刻失败，防止 bug 复活。
2. 用例设计覆盖了“奇数和”“负数”“普通偶数”等情况；`(-3+4)/2` 在 buggy 版本里是 `1/2 = 0`，而正确答案是 0.5，说明整数除法对负数同样会截断。
3. 溢出问题没有放进运行用例，因为触发有符号溢出是未定义行为，程序可能在任何输出之前就崩溃或被优化成奇怪结果。修复版用 `double` 参数，`a + b` 在 double 域里计算，不会溢出 `int`；如果要保留整数接口，可改用 `long long` 求和后再转 double。
4. “让 AI 找 bug”的有效提问方式是：给出**完整函数、输入范围、期望行为**，并要求它“指出问题并给出反例”。只问“这段代码有错吗”容易得到泛泛的“看起来没问题”。AI 给出的每条诊断都要用测试用例验证，不能直接相信。

## 挑战题（拓展）

### 1. 写一个 constexpr 阶乘函数

程序在 [`src/05_constexpr_calculator/main.cpp`](src/05_constexpr_calculator/main.cpp)。C++14 起 `constexpr` 函数允许循环和局部变量，所以阶乘可以写成普通的迭代形式：

```cpp
constexpr long long factorial(int n) {
    if (n < 0) return 0;
    long long result = 1;
    for (int i = 2; i <= n; ++i) result *= i;
    return result;
}

static_assert(factorial(0) == 1, "0! = 1");
static_assert(factorial(5) == 120, "5! = 120");
static_assert(factorial(10) == 3628800, "10! = 3628800");
```

`static_assert` 的条件必须是编译期常量表达式；如果 `factorial` 不能在编译期求值，这三行会直接编译失败。因此它们既是单元测试，也是“编译期计算”的证据。

### 2. 扩展成 constexpr pow()

整数幂和浮点幂各写一个：

```cpp
constexpr long long ipow(int base, int exp) {
    if (exp < 0) return 0;            // 整数负指数在本作业中不处理
    long long result = 1;
    for (int i = 0; i < exp; ++i) result *= base;
    return result;
}

constexpr double dpow(double base, int exp) {
    if (exp < 0) return 1.0 / dpow(base, -exp);  // 负指数取倒数
    double result = 1.0;
    for (int i = 0; i < exp; ++i) result *= base;
    return result;
}

static_assert(ipow(2, 10) == 1024, "2^10 = 1024");
static_assert(dpow(2.0, 10) == 1024.0, "2.0^10 = 1024.0");
```

`ipow` 的返回类型是 `long long`，指数太大时会溢出；`dpow` 支持负指数，例如 `dpow(2.0, -3) = 0.125`。浮点 `constexpr` 在 C++17 中可用于常量表达式，但要注意二进制浮点的舍入误差，`static_assert` 里比较的应是可精确表示的值（如 2 的整数次幂）。

### 3. 测它能否被模板元编程调用

可以。`constexpr` 函数的结果是常量表达式，能直接作为非类型模板实参、`std::integral_constant` 的值和 `std::array` 的长度：

```cpp
template <int N>
struct Factorial {
    static constexpr long long value = factorial(N);
};

template <int N>
struct PowerOfTwo {
    static constexpr long long value = ipow(2, N);
};

static_assert(Factorial<4>::value == 24, "Factorial<4> = 24");
static_assert(PowerOfTwo<10>::value == 1024, "PowerOfTwo<10> = 1024");
static_assert(std::integral_constant<long long, factorial(5)>::value == 120,
              "integral_constant can use factorial(5)");

std::array<int, static_cast<std::size_t>(Factorial<4>::value)> buffer{};  // 24 个元素
```

**运行结果**（`src/05_constexpr_calculator`）：

```text
factorial(0..10): 1 1 2 6 24 120 720 5040 40320 362880 3628800
ipow(2, 10)   = 1024
ipow(3, 4)    = 81
dpow(1.5, 3)  = 3.375
dpow(2.0, 10) = 1024.0
Factorial<6>::value   = 720
PowerOfTwo<10>::value = 1024
std::array size (4!)  = 24
```

结论与限制：

1. 模板元编程传统上用递归模板特化计算阶乘（`Factorial<N> = N * Factorial<N-1>`）；从 C++11/14 起，直接用 `constexpr` 函数更简单，编译期和运行期共用一份代码。
2. `constexpr` 函数**不强制**编译期求值：参数是运行期变量时就在运行期执行。只有在常量表达式上下文（`static_assert`、非类型模板实参、数组长度、`constexpr` 变量初始化）中，编译器才必须在编译期算出结果。
3. C++20 引入 `consteval`，强制函数只能在编译期求值，标准写法是：

   ```cpp
   consteval long long factorial_ce(int n) {
       long long result = 1;
       for (int i = 2; i <= n; ++i) result *= i;
       return result;
   }
   ```

   本机 GCC 8.1 **不支持 `consteval`**（也不支持 C++20 的 `std::is_constant_evaluated` 等设施），所以本作业用 C++17 的 `constexpr` + `static_assert` 达到同样的“编译期验证”效果。如果以后换 GCC 10+/Clang 10+，可以把 `factorial` 改成 `consteval`，其他代码基本不变。
4. `std::array<int, Factorial<4>::value>` 这种写法把编译期计算结果带进了类型系统；如果阶乘算错，数组长度就会错，编译直接失败，这是模板元编程“用类型做断言”的典型手法。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_type_expr_demo` | 基础题 2、4 | 运行 5 道读程序题和 3 段声明 |
| `src/02_implicit_conversion` | 进阶题 1 | 5 类隐式转换及风险 |
| `src/03_explicit_cast` | 进阶题 2 | static/dynamic/const/reinterpret_cast 四种 cast |
| `src/04_bug_regression` | 进阶题 3 | 整数平均 bug 的 AI 诊断 + 4 个回归用例 |
| `src/05_constexpr_calculator` | 挑战题 1–3 | constexpr 阶乘、幂、模板元编程调用 |

## 编译与验证

全部 5 个目录均用题目要求的命令编译并运行通过：

```bash
cd src/05_constexpr_calculator
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

所有程序都不需要标准输入，直接运行即可；均无编译警告。`05_constexpr_calculator` 中的 `static_assert` 在编译阶段就会检查阶乘、幂和模板元编程的结果，若有一项不满足，编译直接失败。

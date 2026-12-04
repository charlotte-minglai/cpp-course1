# 第 12 次课后作业：函数基础、递归与引用

> 题目见 [题目.png](题目.png)。

所有程序均用 MinGW-w64 g++ 8.1.0、`-std=c++17 -Wall -Wextra -fexec-charset=GBK` 实际编译运行；下面粘贴真实输出。地址一类的数值会随运行环境变化，但地址之间的关系（相同/不同）是稳定的。

## L1 · 必做

### 1. 五道选择题（函数原型 / 调用 / 参数传递）

**题目**：完成 5 道关于函数基础的选择题。

**答案**：

**第 1 题**：关于函数原型 `int max(int a, int b);`，下列说法**错误**的是（　）

A. 它声明了返回类型和参数类型  
B. 原型中的参数名 `a`、`b` 可以省略  
C. 有了原型，函数可以先调用、后定义  
D. 原型中的参数名必须与函数定义中的参数名完全相同

**答案：D**。函数原型只需要类型，参数名可以省略，也可以和定义不同；原型的作用是让编译器在调用点检查参数个数和类型。参数名只在原型作用域内有效。

**第 2 题**：执行下面的代码后，`a` 的值是（　）

```cpp
void f(int x) { x = 10; }
int a = 1;
f(a);
```

A. 10　B. 1　C. 0　D. 编译错误

**答案：B**。`f` 的参数是值传递，`x` 是 `a` 的副本，函数内改 `x` 不影响 `a`。要改变 `a` 应写 `void f(int& x)`。

**第 3 题**：判断两个函数是否构成重载，主要依据是（　）

A. 返回类型是否不同  
B. 函数名相同、参数列表不同  
C. 形参名是否不同  
D. 函数体是否不同

**答案：B**。重载要求同一作用域内函数名相同、参数列表（类型、个数、顺序）不同。仅返回类型不同不构成重载，编译器无法根据调用区分；形参名和函数体不参与重载判定。

**第 4 题**：关于默认参数，下列说法正确的是（　）

A. 默认参数必须从参数表最右端开始连续设置  
B. 默认参数可以出现在参数表的任意位置  
C. 同一个函数可以在声明和定义处各写一次默认值  
D. 默认参数必须是全局变量

**答案：A**。例如 `void f(int a, int b = 2, int c = 3);` 合法；`void f(int a = 1, int b);` 非法。同一个默认值只能指定一次（通常在声明处），否则重定义报错。

**第 5 题**：一个正确的递归函数必须具备（　）

A. 至少两个参数  
B. 递归出口，并且每次递归都向出口靠近  
C. 必须返回 `int`  
D. 必须使用引用参数

**答案：B**。没有递归出口会无限递归直到栈溢出；即使有出口，如果递归规模不收敛（例如参数不变）也会栈溢出。返回值类型和参数个数不是必需条件。

### 2. 五道读程序题

**题目**：阅读 5 段程序，写出输出并解释。

**答案**：

**第 1 段：值传递**

```cpp
void modifyValue(int x) { x = 100; cout << "函数内 x = " << x << "\n"; }
int a = 1;
cout << "调用前 a = " << a << "\n";
modifyValue(a);
cout << "调用后 a = " << a << "\n";
```

输出：函数内 `x = 100`，调用后 `a = 1`。原因：值传递复制实参，形参 `x` 是独立变量。

**第 2 段：默认参数**

```cpp
int add(int a, int b = 10) { return a + b; }
cout << add(5) << " " << add(5, 3);
```

输出：`15 8`。`add(5)` 省略第二个实参，使用默认值 10；`add(5, 3)` 显式传入 3。

**第 3 段：静态局部变量**

```cpp
int nextId() { static int id = 0; return ++id; }
cout << nextId() << " " << nextId() << " " << nextId();
```

输出：`1 2 3`。`static int id` 只初始化一次，跨调用保留；如果是普通局部变量，每次都会重新变成 0。

**第 4 段：递归阶乘**

```cpp
unsigned long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}
cout << factorial(5);
```

输出：`120`。递归展开为 `5 * 4 * 3 * 2 * 1`，`n <= 1` 是出口。

**第 5 段：返回引用**

```cpp
int& elementAt(vector<int>& v, int index) { return v[index]; }
vector<int> v{10, 20, 30};
int& r = elementAt(v, 1);
r = 99;
cout << v[0] << " " << v[1] << " " << v[2];
```

输出：`10 99 30`。函数返回的是 `v[1]` 的引用，`r` 与 `v[1]` 是同一个对象，改 `r` 就改了容器元素。

**运行结果**（`src/02_read_program`，五段合并运行）：

```text
第 1 段：调用前 a = 1
  函数内 x = 100
第 1 段：调用后 a = 1
第 2 段：add(5) = 15，add(5, 3) = 8
第 3 段：nextId() = 1，再次 nextId() = 2，第三次 = 3
第 4 段：factorial(5) = 120
第 5 段：修改后 v = 10, 99, 30
```

### 3. 实现 4 个基础函数：max / min / swap / factorial

**题目**：实现求最大值、最小值、交换两个数、求阶乘四个函数。

**答案**：

```cpp
int maxOf(int a, int b) { return a > b ? a : b; }
double maxOf(double a, double b) { return a > b ? a : b; }   // 重载
int minOf(int a, int b) { return a < b ? a : b; }

void swapValues(int& a, int& b) {   // 必须用引用，值传递交换不了
    int temp = a; a = b; b = temp;
}

unsigned long long factorial(int n) {
    if (n < 0) return 0;
    unsigned long long result = 1;
    for (int i = 2; i <= n; ++i) result *= i;
    return result;
}
```

要点：

- `maxOf` 用重载同时支持 `int` 和 `double`，调用时按实参类型选择。
- `swap` 必须用引用或指针；如果写 `void swap(int a, int b)`，交换的只是副本。
- 阶乘增长极快：`20! = 2432902008176640000` 刚好放进 64 位无符号整数，`21!` 就溢出了。负数没有阶乘，这里返回 0 作为错误标记；更严谨的做法是抛异常或使用 `std::optional`。

**运行结果**（`src/03_basic_functions`）：

```text
maxOf(3, 7) = 7，maxOf(2.5, 1.5) = 2.5
minOf(3, 7) = 3
交换前：a = 3，b = 8
交换后：a = 8，b = 3
0! = 1
5! = 120
10! = 3628800
20! = 2432902008176640000
注意：21! 已超出 unsigned long long 的范围。
```

### 4. 运行一个函数基础 demo

**题目**：运行一个综合 demo，演示函数原型、重载、默认参数和值/引用传递。

**答案**：程序把函数定义放在 `main` 之后，靠前面的函数原型让 `main` 能调用；演示了：

- 三个 `add` 重载：`int,int`、`double,double`、`int,int,int`；
- 默认参数：`power(5)` 使用默认指数 2，`power(2, 10)` 显式传参；
- 默认参数 `repeat(text, times = 2)`；
- 值传递 `addOne(int)` 与引用传递 `addOneRef(int&)` 的差异。

**运行结果**（`src/04_function_demo`）：

```text
重载：add(2, 3) = 5
重载：add(2.5, 3.5) = 6
重载：add(1, 2, 3) = 6
默认参数：power(5) = 25，power(2, 10) = 1024
默认参数 repeat("Hi")：Hi Hi 
显式参数 repeat("Go", 3)：Go Go Go 
值传递后 v = 10（函数改的是副本）
引用传递后 v = 11（函数改的是原变量）
```

## L2 · 进阶

### 5. 递归实现 fib(n) + 记忆化

**题目**：用递归实现 Fibonacci 数列，并加入记忆化优化。

**答案**：

```cpp
unsigned long long solve(int n) {
    ++calls;
    if (n < 2) return n;
    if (memo[n] != 0) return memo[n];
    memo[n] = solve(n - 1) + solve(n - 2);
    return memo[n];
}
```

朴素递归的问题：`fib(n)` 会重复计算大量子问题，时间复杂度 O(2^n)。例如 `fib(35)` 需要约 2986 万次调用。记忆化把已经算过的结果存进数组，每个 `n` 只真正计算一次，时间复杂度降为 O(n)，空间 O(n)。

程序对比：

- 朴素递归 `fib(35)`：结果 9227465，调用 29860703 次；
- 记忆化 `fib(35)`：结果相同，调用 69 次；
- 记忆化 `fib(50)`：12586269025，调用 99 次。

进一步优化：只保留最近两个值即可把空间降为 O(1)（迭代写法）；递归深度为 n，n 很大时会栈溢出，OJ 上要注意范围。`unsigned long long` 能放下 `fib(93)`，`fib(94)` 左右就会溢出。

**运行结果**（`src/05_fib_memo`）：

```text
朴素递归 fib(35) = 9227465，调用次数 = 29860703
记忆化递归 fib(35) = 9227465，调用次数 = 69
记忆化 fib(50) = 12586269025，调用次数 = 99
记忆化把指数级重复计算降为 O(n)；代价是需要 O(n) 的缓存空间。
```

### 6. 三种参数传递各写一遍

**题目**：分别用值传递、引用传递、指针传递写函数，并比较效果。

**答案**：

```cpp
void byValue(int x)      { x += 100; }        // 改副本
void byReference(int& x) { x += 100; }        // 改原对象
void byPointer(int* x)   { if (x) *x += 100; } // 通过地址改原对象
void byConstReference(const int& x) { /* 只读 */ }
```

| 方式 | 函数内地址 | 能否改实参 | 能否为空 | 适用场景 |
| --- | --- | --- | --- | --- |
| 值传递 `T x` | 与实参不同（副本） | 否 | 不适用 | 小对象、只读、需要独立副本 |
| 引用 `T& x` | 与实参相同 | 是 | 否 | 需要修改实参、避免拷贝 |
| 指针 `T* x` | 保存实参地址 | 是（解引用后） | 可以 | 需要表示“没有对象”、数组、C 接口 |
| const 引用 `const T& x` | 与实参相同 | 否 | 否 | 大对象只读、避免拷贝 |

程序输出中，`a` 的地址与引用/指针函数内的地址相同，与值传递函数内的地址不同；值传递后 `a` 仍为 1，引用后变 101，指针后变 201。

**运行结果**（`src/06_param_passing`，地址值可能随环境变化）：

```text
初始 a = 1，a 的地址 = 0x61fe4c
  值传递：函数内 x 的地址 = 0x61fe20
  值传递：函数内修改后 x = 101
值传递调用后 a = 1

  引用传递：函数内 x 的地址 = 0x61fe4c
  引用传递：函数内修改后 x = 101
引用传递调用后 a = 101

  指针传递：形参保存的地址 = 0x61fe4c
  指针传递：函数内修改后 *x = 201
指针传递调用后 a = 201

  const 引用：只读，x = 201，地址 = 0x61fe4c
结论：值传递复制实参，函数内地址不同；引用和指针都操作原对象，引用语法更安全（不能为空、不能重新绑定），指针更灵活（可为空、可改指向）。
```

### 7. 用 initializer_list 写 print_func

**题目**：用 `std::initializer_list` 实现一个打印函数。

**答案**：

```cpp
template <typename T>
void printFunc(const std::string& label, std::initializer_list<T> values) {
    std::cout << label << "（" << values.size() << " 个）：";
    for (const auto& value : values) std::cout << value << " ";
    std::cout << "\n";
}

template <typename T>
T sumOf(std::initializer_list<T> values) {
    return std::accumulate(values.begin(), values.end(), T{});
}
```

要点：

- `initializer_list<T>` 是轻量视图，内部指向编译器生成的只读数组，拷贝它只复制指针和长度，不复制元素。
- 元素是 `const T`，不能通过 `initializer_list` 修改原值。
- 不要返回 `initializer_list`：它不拥有元素，底层数组的生命周期通常只到当前完整表达式结束。
- 花括号调用 `printFunc("整数", {1,2,3})` 时，模板参数 `T` 可以从列表元素推导出来；字符串列表因为元素是 `const char*`，需要显式写 `printFunc<std::string>` 才能按 `std::string` 打印。
- `std::accumulate` 的初值写 `T{}`，空列表时也能得到 0。

**运行结果**（`src/07_initializer_list_print`）：

```text
整数（5 个）：1 2 3 4 5 
小数（3 个）：1.5 2.5 3.5 
字符串（3 个）：珞珈 东湖 樱花 
整数和 = 15
小数和 = 7.5
initializer_list 只保存元素的只读视图，不拥有元素；常用于固定个数的初始化参数。
```

### 8. OJ：Fibonacci + 汉诺塔 + N!

**题目**：完成 Fibonacci、汉诺塔、N 的阶乘三个递归题。

**答案**：

1. **Fibonacci**：`fib(0)=0, fib(1)=1, fib(n)=fib(n-1)+fib(n-2)`（n≥2）。演示程序用迭代实现避免重复计算，`fib(10)=55`，`fib(50)=12586269025`。
2. **汉诺塔**：把 n 个盘子从 `from` 借助 `aux` 移到 `to`，步骤为：先移 n-1 个到 `aux`，再把最大的移到 `to`，最后把 n-1 个从 `aux` 移到 `to`。递归出口是 `n == 0`。最少步数为 `2^n - 1`，所以 n=3 是 7 步，n=20 是 1048575 步。
3. **N 的阶乘**：`0! = 1`，`n! = n * (n-1)!`。`unsigned long long` 最大约 1.8×10^19，`20!` 可以放下，`21!` 溢出；更大阶乘需要高精度大整数。

**运行结果**（`src/08_oj_recursion`）：

```text
1) Fibonacci：fib(10) = 55，fib(50) = 12586269025
2) 汉诺塔 n = 3：
  第 1 步：A -> C
  第 2 步：A -> B
  第 3 步：C -> B
  第 4 步：A -> C
  第 5 步：B -> A
  第 6 步：B -> C
  第 7 步：A -> C
   共 7 步，公式 2^3 - 1 = 7
3) n = 20 的汉诺塔步数 = 1048575（不再打印每一步）
4) 阶乘：0! = 1，5! = 120，20! = 2432902008176640000
   21! 已超过 unsigned long long 最大值 18446744073709551615，需要大整数库。
```

## L3 · 挑战

### 9. 设计 Money 类（加、减、乘）

**题目**：设计一个 `Money` 类，支持加、减、乘运算。

**答案**：金额不能用 `double` 直接存（0.1 + 0.2 不等于 0.3），内部用“分”作为整数单位：

```cpp
class Money {
public:
    Money(long long yuan, int fen) : cents_(yuan * 100 + fen) {}
    Money operator+(const Money& rhs) const { return fromCents(cents_ + rhs.cents_); }
    Money operator-(const Money& rhs) const { return fromCents(cents_ - rhs.cents_); }
    Money operator*(long long factor) const { return fromCents(cents_ * factor); }
    Money multiply(double factor) const {
        return fromCents(static_cast<long long>(std::llround(cents_ * factor)));
    }
private:
    long long cents_;
};
```

设计说明：

- **加减**：分直接相加/相减；减法允许结果为负，输出时单独处理符号。
- **整数倍**：`operator*(long long)`，如 `a * 3`。若同时提供 `operator*(double)`，`a * 3` 会在 `long long` 和 `double` 两个重载间产生二义性，因此小数倍改用命名函数 `multiply(1.5)`，语义更明确。
- **小数倍**：金额乘 1.5 后可能不是整数分，用 `std::llround` 四舍五入到分，并说明这是业务上的近似。
- **不提供 `Money * Money`**：两个金额相乘没有业务意义（单位会变成“平方元”）。
- 输出重载 `operator<<`，格式化为 `12.50`，不足两位补 0；这是展示用途，正式项目还应处理千分位、货币符号、本地化。
- 超出 `long long` 范围会溢出，真实金融系统应使用定点大整数库并检查溢出。

**运行结果**（`src/09_money`）：

```text
a = 12.50，b = 3.75，c = 5.50
a + b = 16.25
a - b = 8.75
b - a = -8.75
a * 3（整数倍）= 37.50
a.multiply(1.5)（小数倍，四舍五入到分）= 18.75
累加 a+b+c = 21.75
内部以分为单位存储：a.cents() = 1250
用整数分避免浮点误差；乘以小数时明确做一次四舍五入。
```

### 10. 把 L1 函数升级为模板

**题目**：把 max、min、swap、factorial 升级为函数模板。

**答案**：

```cpp
template <typename T> T maxOf(T a, T b) { return a > b ? a : b; }
template <typename T> T minOf(T a, T b) { return a < b ? a : b; }
template <typename T> void swapValues(T& a, T& b) { T t = a; a = b; b = t; }
template <typename T> T factorial(T n) {
    T result = 1;
    for (T i = 2; i <= n; ++i) result *= i;
    return result;
}
```

升级后一份代码可用于 `int`、`double`、`std::string`（max/min/swap）等类型。注意：

- 模板对类型有“隐式要求”：`maxOf` 要求 `T` 支持 `>`，`swapValues` 要求可拷贝赋值；不满足时在实例化处报错。
- 两个实参类型不同时（如 `maxOf(3, 4.5)`）无法推导出唯一的 `T`；可以显式写 `maxOf<double>(3, 4.5)`，或增加两个类型参数并用 `std::common_type` 求公共类型，程序中用 `maxMixed` 演示。
- `factorial<T>` 的返回类型是 `T`，调用 `factorial<int>(10)` 会按 int 计算；大阶乘应显式指定 `unsigned long long`，否则可能溢出。
- 模板通常定义在头文件中，以便每个使用它的翻译单元都能实例化。

**运行结果**（`src/10_l1_templates`）：

```text
maxOf(3, 7) = 7，maxOf(2.5, 1.5) = 2.5
maxOf(string) = banana
minOf(3, 7) = 3
swap int 后：a = 8，b = 3
swap string 后：s1 = right，s2 = left
factorial<unsigned long long>(20) = 2432902008176640000
factorial<int>(10) = 3628800
maxMixed(3, 4.5) = 4.5（公共类型为 double）
模板要求 T 支持 >、<、拷贝和循环比较；自定义类型需要提供相应运算符。
```

### 11. 用 AI 写一个 sorted_set（AI 版 vs 手写版）

**题目**：借助 AI 写一个有序集合 `sorted_set`，并与手写版本比较。

**答案**：按“AI 写一份”的要求给出两个独立目录：

- `src/11_sorted_set_ai`：AI 风格，模板类 `SortedSet<T>`，内部用 `std::set<T>`，提供 `insert`（返回是否新增）、批量插入、`erase`、`contains`、`size`、`min`/`max`、迭代器、`operator<<`，空集合取 min/max 时抛 `std::logic_error`。
- `src/11_sorted_set_hand`：手写风格，固定 `int`，内部用有序 `std::vector<int>`，`insert`/`erase` 用 `lower_bound` 找位置，`contains` 用 `binary_search`。

两者对同一组数据 `{5,3,8,3,1,9,5}` 的结果一致：去重后为 `{1,3,5,8,9}`，重复插入被忽略，删除 8 后为 `{1,3,5,9}`。

| 对比维度 | AI 版 | 手写版 |
| --- | --- | --- |
| 泛型能力 | 模板，支持 int/string/任意可比较类型 | 只支持 int |
| 底层结构 | `std::set`（红黑树），插入/删除/查找 O(log n) | 有序 `vector`，查找 O(log n)，插入/删除因搬移元素为 O(n) |
| 接口 | 迭代器、批量插入、min/max、异常检查，接近 STL 风格 | 只有 insert/erase/contains/size/min/max/print，够用但简单 |
| 代码量 | 多，模板与迭代器 typedef 对初学者偏重 | 少，逻辑一眼能看懂 |
| 正确性 | 去重、排序、删除、边界检查都正确；依赖 `std::set` 的成熟实现 | 去重、排序、删除都正确；空集合调用 min/max 是未定义行为（未加检查） |
| 风险 | 容易过度设计；异常/迭代器失效等细节需要测试 | 功能少、扩展性差；插入大量数据时搬移成本高 |

结论：AI 版适合作为通用组件起点，但要补单元测试和边界处理；手写版适合教学和小规模数据，代码可控。实际选择取决于是否需要泛型、性能要求和维护成本。

**运行结果**（`src/11_sorted_set_ai`）：

```text
insert(5) -> 新增
insert(3) -> 新增
insert(8) -> 新增
insert(3) -> 重复，忽略
insert(1) -> 新增
insert(9) -> 新增
insert(5) -> 重复，忽略
numbers：{1, 3, 5, 8, 9}
size = 5，min = 1，max = 9
contains(8) = true，contains(7) = false
erase(8) = 成功
erase(8) 再来一次 = 不存在
numbers = {1, 3, 5, 9}
words：{apple, orange, pear}
words.min() = apple，words.max() = pear
```

**运行结果**（`src/11_sorted_set_hand`）：

```text
insert(5) -> 新增
insert(3) -> 新增
insert(8) -> 新增
insert(3) -> 重复，忽略
insert(1) -> 新增
insert(9) -> 新增
insert(5) -> 重复，忽略
numbers：{1, 3, 5, 8, 9}
size = 5，min = 1，max = 9
contains(8) = true，contains(7) = false
erase(8) = 成功
erase(8) 再来一次 = 不存在
numbers：{1, 3, 5, 9}
手写版只支持 int；插入/删除是 O(n) 的搬移，查找是 O(log n)。
```

### 12. 自动生成单元测试

**题目**：为本次作业的函数自动生成单元测试。

**答案**：用宏实现一个极简测试框架，覆盖 L1/L2 的函数和 Money 的基本运算：

```cpp
#define CHECK_EQ(actual, expected)                                      \
    do {                                                                \
        auto actualValue = (actual);                                    \
        auto expectedValue = (expected);                                \
        if (actualValue == expectedValue) { ++passed; /* PASS */ }      \
        else { ++failed; /* 打印实际值与期望值 */ }                     \
    } while (0)
```

测试内容（共 21 项）：

- `maxOf`：正数、负数、`double`、`std::string`；
- `minOf`：正数、负数；
- `swapValues`：`int` 与 `std::string`；
- `factorial`：0、5、10、20；
- `fibonacci`：0、10、20；
- `hanoiMoves`：3、10；
- `Money`：加法 12.50 + 3.75 = 16.25，整数倍 12.50 × 3 = 37.50。

设计要点：

- `CHECK_EQ` 把实际值和期望值各求值一次，避免宏参数重复求值的副作用；宏内用 `do { ... } while (0)` 保证作为一条语句使用。
- 失败时打印表达式文本、实际值、期望值和行号；全部通过时返回 0，有失败返回 1，便于 CI 判断。
- 边界用例很重要：0 的阶乘、负数的 max/min、空容器、重复元素、溢出边界都应覆盖；本程序只选代表性用例。
- 真正项目中可换用 GoogleTest/Catch2，用 `ctest` 或构建系统自动发现并运行测试；本作业用单文件宏框架便于演示。

**运行结果**（`src/12_unit_tests`）：

```text
===== L1 函数测试 =====
[PASS] maxOf(3, 7) == 7
[PASS] maxOf(-2, -5) == -2
[PASS] maxOf(2.5, 1.5) == 2.5
[PASS] maxOf(std::string("apple"), std::string("banana")) == std::string("banana")
[PASS] minOf(3, 7) == 3
[PASS] minOf(-2, -5) == -5
[PASS] x == 2
[PASS] y == 1
[PASS] s1 == std::string("right")
[PASS] s2 == std::string("left")
[PASS] factorial(0) == 1ULL
[PASS] factorial(5) == 120ULL
[PASS] factorial(10) == 3628800ULL
[PASS] factorial(20) == 2432902008176640000ULL
===== L2 递归测试 =====
[PASS] fibonacci(0) == 0ULL
[PASS] fibonacci(10) == 55ULL
[PASS] fibonacci(20) == 6765ULL
[PASS] hanoiMoves(3) == 7ULL
[PASS] hanoiMoves(10) == 1023ULL
===== Money 运算测试 =====
[PASS] addMoney(a, b).cents == 1625LL
[PASS] multiplyMoney(a, 3).cents == 3750LL
===== 汇总 =====
通过 21 项，失败 0 项
全部测试通过。
```

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/02_read_program` | L1 第 2 题 | 5 段读程序题，合并运行并输出 |
| `src/03_basic_functions` | L1 第 3 题 | max/min/swap/factorial 四个函数 |
| `src/04_function_demo` | L1 第 4 题 | 原型、重载、默认参数、值/引用传递 demo |
| `src/05_fib_memo` | L2 第 5 题 | 递归 Fibonacci + 记忆化，对比调用次数 |
| `src/06_param_passing` | L2 第 6 题 | 值、引用、指针三种参数传递 |
| `src/07_initializer_list_print` | L2 第 7 题 | initializer_list 版 printFunc |
| `src/08_oj_recursion` | L2 第 8 题 | Fibonacci、汉诺塔、N! 三道 OJ 题 |
| `src/09_money` | L3 第 9 题 | Money 类：加、减、整数倍/小数倍 |
| `src/10_l1_templates` | L3 第 10 题 | L1 四个函数升级为模板 |
| `src/11_sorted_set_ai` | L3 第 11 题 | AI 风格模板 SortedSet（std::set） |
| `src/11_sorted_set_hand` | L3 第 11 题 | 手写 int 版 SortedSet（有序 vector） |
| `src/12_unit_tests` | L3 第 12 题 | 宏框架自动单元测试，21 项全部通过 |

# 第 28 次课后作业：运算符重载

> 题目见 [题目.png](题目.png)。

说明：任务卡引用教材例 8-1/8-2/8-3，教材原文未随任务卡提供。本作业按章节进度重建了三个递进示例：8-1 用**成员函数**重载 `+`、`-`；8-2 改用**友元/非成员函数**重载，使 `double + Complex` 也能成立；8-3 增加复合赋值 `+=`、前置/后置 `++`、相等比较 `==` 和输出 `<<`。第 4 题在 8-3 的 `Complex` 上补充 `*`、`/` 友元重载。所有输出均来自 `src/` 中实际编译运行结果（MinGW-w64 g++ 8.1.0，`-std=c++17 -Wall -Wextra -fexec-charset=GBK`）。

## 基础题（必做）

### 1. 默写不能重载的 5 个运算符与“只许成员函数重载”的 5 个运算符

**题目**：写出 C++ 中不能重载的 5 个运算符，以及只能重载为非静态成员函数的 5 个运算符。

**答案**：

**不能重载的 5 个运算符**（标准 [over.oper] 明确排除）：

| 运算符 | 名称 | 不能重载的原因 |
| --- | --- | --- |
| `::` | 作用域解析 | 它决定名字查找的作用域，属于语言的基本语法，重载会破坏名字解析 |
| `.` | 成员访问 | 成员访问必须由编译器直接解析，重载会让对象布局和访问语义失控 |
| `.*` | 指向成员的指针访问 | 与 `.*`/`->*` 的成员指针语义绑定，标准不允许改写 |
| `?:` | 三目条件运算符 | 它有“只求值一个分支”的特殊求值规则，无法用普通函数表达 |
| `sizeof` | 求字节数 | 它是编译期运算符，结果由类型决定，不是运行期函数调用 |

补充：`typeid`、`alignof`、`noexcept`、`static_cast`/`dynamic_cast`/`const_cast`/`reinterpret_cast` 等也不能重载。题目要求 5 个，以上表为准。

**只能重载为非静态成员函数的 5 个运算符**：

| 运算符 | 名称 | 典型声明 |
| --- | --- | --- |
| `=` | 赋值 | `T& operator=(const T&);` |
| `[]` | 下标 | `T& operator[](std::size_t);` |
| `()` | 函数调用 | `R operator()(Args...);` |
| `->` | 成员访问箭头 | `T* operator->();` |
| 类型转换 | conversion function | `operator int() const;`（没有 `operator` 关键字后的符号） |

这五个（以及 `->*`）必须写成类的非静态成员函数，不能写成全局函数或友元。原因是它们的左操作数在语义上必须是本类对象：`a = b`、`a[i]`、`a(args)`、`p->x` 都要求 `a`/`p` 是对象本身，由成员函数实现才能保证访问控制和语义一致。`src/06_illegal_overload_compile_error` 故意写了非法版本，GCC 8.1.0 的实际诊断如下（完整输出见该目录 `说明.md`）：

```text
illegal.cpp:18:26: error: 'X& operator=(X&, const X&)' must be a nonstatic member function
illegal.cpp:19:24: error: 'int& operator[](X&, int)' must be a nonstatic member function
illegal.cpp:20:23: error: 'int operator()(X&, int)' must be a nonstatic member function
illegal.cpp:21:18: error: 'int operator->(X&)' must be a nonstatic member function
```

而对 `::`、`.`、`.*`、`?:`、`sizeof`，编译器在解析阶段就报 `expected type-specifier before ... token`，因为它们根本不能构成合法的运算符函数名。

### 2. 写出前置 ++ 与后置 ++ 的成员函数重载原型

**题目**：写出前置 `++` 和后置 `++` 作为成员函数重载时的函数原型，并说明区别。

**答案**：

```cpp
class T {
public:
    T& operator++();       // 前置 ++：++obj
    T operator++(int);     // 后置 ++：obj++，参数 int 只是哑元，用来区分重载
};
```

典型实现：

```cpp
T& T::operator++() {       // 前置：先修改，返回自身引用
    // 更新 *this
    return *this;
}

T T::operator++(int) {     // 后置：先保存旧值，再修改，返回旧值副本
    T old(*this);
    ++(*this);             // 复用前置版本
    return old;
}
```

区别与要点：

- 前置版本返回 `T&`，因为它返回修改后的对象本身，可以作为左值继续使用（`++++obj` 合法）；后置版本返回 `T`（按值），因为返回的是修改前的临时副本，不能返回局部对象的引用。后置返回 `const T` 可以进一步禁止 `obj++++`，但不是必须。
- 后置版本的 `int` 参数没有名字、也从不使用，唯一作用是让两个 `operator++` 构成重载；调用 `obj++` 时编译器自动传 0，调用 `obj++(5)` 则是普通函数调用，不是后置自增。
- 前置通常比后置高效：后置需要构造并返回一个旧值副本；对重对象，习惯上优先用 `++obj`。
- 前置/后置也可以重载为友元/非成员函数，但需要引用参数，且后置同样要加哑元 `int`；作为成员函数最自然。
- 本题 `Complex` 的 `++` 约定为“实部加 1”，输出见第 3 题：`++c` 后 `c=2+2i`，`c++` 返回旧值 `2+2i` 而 `c` 变为 `3+2i`。

## 进阶题（熟练）

### 3. 上机完成例 8-1/8-2/8-3 并预测全部输出

**题目**：运行三个运算符重载示例，先预测输出再对照实际结果。

**答案**：三个示例按“成员函数 → 友元函数 → 复合赋值/自增/比较/输出”递进。

**运行前预测（按代码推演）**：

- 例 8-1：`c1=1+2i`，`c2=3+4i`；`c1+c2=4+6i`；`c1-c2=-2-2i`；`c1+2.5` 把 2.5 隐式转成 `2.5+0i`，得 `3.5+2i`；`c1-0.5=0.5+2i`。`2.5+c1` 不能编译，因为成员 `operator+` 要求左操作数是 `Complex`。
- 例 8-2：与 8-1 相同的四行，再加上 `2.5+c1=3.5+2i` 和 `c1+2.5=3.5+2i`；非成员函数的两个操作数都能隐式转换，所以左右交换都成立。
- 例 8-3：初始 `1+2i`；`d=++c` 后 `d=2+2i`、`c=2+2i`；`e=c++` 后 `e=2+2i`（旧值）、`c=3+2i`；`c+=(4-1i)` 后 `c=7+1i`；`c==(7,1)` 为 `true`，`c==(7,2)` 为 `false`。

**例 8-1 实际输出**（`src/01_example_8_1`）：

```text
c1 = 1+2i
c2 = 3+4i
c1 + c2 = 4+6i
c1 - c2 = -2-2i
c1 + 2.5 = 3.5+2i
c1 - 0.5 = 0.5+2i
说明：2.5 + c1 不能编译，因为成员 operator+ 要求左操作数是 Complex。
```

**例 8-2 实际输出**（`src/02_example_8_2`）：

```text
c1 = 1+2i
c2 = 3+4i
c1 + c2 = 4+6i
c1 - c2 = -2-2i
2.5 + c1 = 3.5+2i
c1 + 2.5 = 3.5+2i
说明：非成员 operator+ 的两个操作数都可以做隐式转换，所以 2.5 + c1 与 c1 + 2.5 都成立。
```

**例 8-3 实际输出**（`src/03_example_8_3`）：

```text
初始 c = 1+2i
d = ++c 后：d = 2+2i，c = 2+2i
e = c++ 后：e = 2+2i，c = 3+2i
c += (4-1i) 后：c = 7+1i
c == Complex(7,1) ? true
c == Complex(7,2) ? false
```

关键代码（`03_example_8_3/main.cpp`）：

```cpp
Complex& operator++() {          // 前置
    ++re_;
    return *this;
}

Complex operator++(int) {        // 后置，哑元 int
    Complex old(*this);
    ++re_;
    return old;
}

Complex& operator+=(const Complex& other) {
    re_ += other.re_;
    im_ += other.im_;
    return *this;
}
```

对比 8-1 与 8-2：成员 `operator+` 的隐含左操作数是 `*this`，所以 `2.5 + c1` 找不到匹配（`2.5` 不是 `Complex`，不能调用成员函数）；友元/非成员 `operator+` 的两个参数都参与隐式转换，`2.5` 先转成 `Complex(2.5,0)`，因此交换律成立。`operator<<` 也必须是友元/非成员，原因见第 6 题。

### 4. 为例 8-3 补充 *、/ 运算符的友元重载

**题目**：在例 8-3 的 `Complex` 上增加 `*` 和 `/` 的友元重载，并验证结果。

**答案**：复数乘除法公式：

```text
(a+bi)(c+di) = (ac − bd) + (ad + bc)i
(a+bi)/(c+di) = [(a+bi)(c−di)] / (c²+d²)
              = [(ac + bd) + (bc − ad)i] / (c²+d²)
```

实现为友元，使 `2 * c1`、`c1 * 2` 都能成立；除法先检查分母 `c²+d²` 是否为 0，为 0 时抛 `std::runtime_error`：

```cpp
Complex operator*(const Complex& a, const Complex& b) {
    return Complex(a.re_ * b.re_ - a.im_ * b.im_,
                   a.re_ * b.im_ + a.im_ * b.re_);
}

Complex operator/(const Complex& a, const Complex& b) {
    double denominator = b.re_ * b.re_ + b.im_ * b.im_;
    if (denominator == 0.0) throw std::runtime_error("复数除法：除数为零");
    return Complex((a.re_ * b.re_ + a.im_ * b.im_) / denominator,
                   (a.im_ * b.re_ - a.re_ * b.im_) / denominator);
}
```

验证：`c1=1+2i`、`c2=3+4i`，`c1*c2 = (3−8)+(4+6)i = -5+10i`；`c1/c2 = (11+2i)/25 = 0.44+0.08i`；`(c1*c2)/c2` 回到 `1+2i`；`c1/0` 被捕获并提示除数为零。

**运行结果**（`src/04_complex_mul_div`）：

```text
c1 = 1+2i，c2 = 3+4i
c1 * c2 = -5+10i
c1 / c2 = 0.44+0.08i
2 * c1 = 2+4i
c1 * 2 = 2+4i
c1 / 2 = 0.5+1i
(c1 * c2) / c2 = 1+2i
c1 / 0 抛出异常，捕获：复数除法：除数为零
```

## 挑战题（拓展）

### 5. 亲手复现指针悬挂崩溃，再用重载 = 修复（例：string 类）

**题目**：写一个管理 `char*` 的字符串类，先用编译器默认的浅拷贝复现崩溃，再通过重载 `=` 修复。

**答案**：

**崩溃原因**：`BadString` 只写了构造函数和析构函数，没有写拷贝构造/拷贝赋值。编译器生成的拷贝赋值只是逐个成员赋值，于是 `b = a` 之后 `b.data_` 和 `a.data_` 指向**同一块堆内存**：

1. `b` 原来管理的 `"world"` 缓冲区失去唯一指针，内存泄漏；
2. 修改 `b[0]` 会同时改到 `a`，两个对象不再是独立的值；
3. 函数结束时 `b` 和 `a` 的析构函数各对同一指针执行一次 `delete[]`，即**双重释放（double free）**。堆管理器检测到同一块内存被释放两次，进程以 Windows 堆损坏状态 `0xC0000374`（十进制 `-1073740940`）异常终止；在 Linux 上通常表现为 `free(): double free detected` 或 `SIGABRT`。

**复现输出**（`./app.exe crash`，该模式故意崩溃）：

```text
==== 浅拷贝导致的悬挂指针/双重释放 ====
a = hello，b = world
a 的缓冲区地址 = 0xfb6fb0
b 的缓冲区地址 = 0xfb1450

执行 b = a 后：
a = hello，b = hello
a 的缓冲区地址 = 0xfb6fb0
b 的缓冲区地址 = 0xfb6fb0（与 a 相同，说明只复制了指针）
修改 b[0] 后：a = Hello，b = Hello（a 也被改成了 Hello）
作用域结束，a、b 依次析构，同一块内存被 delete[] 两次……
```

进程退出码：`-1073740940`（十六进制 `0xC0000374`，`STATUS_HEAP_CORRUPTION`）。注意：地址每次运行可能不同，但 `a` 与 `b` 地址相同、以及最后的异常退出是稳定现象。

**修复**：遵循“三法则”（Rule of Three）：只要需要自定义析构函数，通常也需要自定义拷贝构造和拷贝赋值。`FixedString` 的拷贝构造重新 `new[]` 并复制内容；拷贝赋值采用“复制并交换”（copy-and-swap）：

```cpp
FixedString& FixedString::operator=(const FixedString& other) {
    if (this != &other) {
        FixedString tmp(other);   // 先深拷贝，若抛异常 *this 不变
        swap(tmp);                // 再交换指针，旧资源随 tmp 析构释放
    }
    return *this;
}
```

这样 `b = a` 后 `b` 拥有独立缓冲区，修改 `b[0]` 不影响 `a`；自赋值 `c = c` 也安全（`tmp` 是副本，交换后内容不变）；析构时每个对象释放自己的内存，不会双重释放。若需要移动语义，还应补移动构造/移动赋值，形成“五法则”。

**修复后输出**（`./app.exe`，默认模式）：

```text
==== 重载 operator= 后的深拷贝 ====
a = hello，b = world
a 的缓冲区地址 = 0xf76d30
b 的缓冲区地址 = 0xf76d50

执行 b = a 后：
a 的缓冲区地址 = 0xf76d30
b 的缓冲区地址 = 0xf71440（与 a 不同，说明复制了内容）
修改 b[0] 后：a = hello，b = Hello（互不影响）
自赋值 c = c 后：c = self
析构正常，程序退出码 0。
```

（缓冲区地址每次运行可能不同；关键是 `a` 与 `b` 的地址不同、修改互不影响，且进程正常退出。）

### 6. 思考：为什么 << 必须重载为非成员函数？

**题目**：解释为什么 `operator<<` 通常（对自定义类而言）必须重载为非成员函数。

**答案**：`a << b` 的语义是“把 `b` 写到流 `a` 里”，左操作数是 `std::ostream`，右操作数才是自定义类对象。如果把 `operator<<` 写成自定义类的成员函数：

```cpp
class Complex {
public:
    std::ostream& operator<<(std::ostream& os) const;  // 错误的方向
};
```

那么调用形式会变成 `c << cout`，即“对象在左、流在右”，与 `cout << c` 的书写习惯相反；而 `cout << c` 会被解释为“调用 `ostream` 的成员 `operator<<`”，编译器不会去看 `Complex` 的成员。因此成员版本无法支持 `cout << c`。

正确的做法是写成非成员函数（通常声明为 `friend` 以便访问私有成员）：

```cpp
std::ostream& operator<<(std::ostream& os, const Complex& c) {
    os << c.re_ << "+" << c.im_ << "i";
    return os;
}
```

要点：

- 左操作数是 `std::ostream&`，右操作数是 `const Complex&`，这样 `cout << c`、`cerr << c`、`ostringstream << c` 都可用。
- 返回 `std::ostream&`，才能链式调用 `cout << a << b << endl`；返回 `void` 会破坏链式表达式。
- 不能把它加进 `std::ostream` 类里，因为标准库的 `ostream` 不能由用户修改；所以只能写成全局/友元函数，由 ADL（实参依赖查找）在 `Complex` 所在命名空间找到它。
- 严格说“必须”是实践上的必须：如果能把成员函数加进 `ostream`，左操作数就对了；但用户无法修改标准库，因此对自定义类型，非成员（友元）是唯一可行且惯用的写法。输入运算符 `>>` 同理，左操作数是 `std::istream&`，也应为非成员。
- 如果不需要访问私有成员，可以只提供公有 getter，把 `operator<<` 写成普通非成员函数而不加 `friend`；本题为了直接读 `re_`/`im_`，用了友元。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_example_8_1` | 进阶题 3（例 8-1） | 成员函数重载 `+`、`-`，演示 `2.5 + c1` 不成立 |
| `src/02_example_8_2` | 进阶题 3（例 8-2） | 友元/非成员重载 `+`、`-`、`<<`，支持 `2.5 + c1` |
| `src/03_example_8_3` | 进阶题 3（例 8-3） | `+=`、前置/后置 `++`、`==`、`<<` |
| `src/04_complex_mul_div` | 进阶题 4 | 友元重载 `*`、`/`，含除零异常 |
| `src/05_string_dangling` | 挑战题 5 | 默认运行深拷贝修复版；`./app.exe crash` 复现浅拷贝双重释放 |
| `src/06_illegal_overload_compile_error` | 基础题 1 | 故意编译失败，`说明.md` 记录非法运算符的实际诊断；不参与统一编译 |

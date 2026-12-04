# 第八次课后作业：地址、字节序与类型认知

> 题目见 [题目.png](题目.png)。按任务卡三档作答：L1·必做、L2·进阶、L3·挑战。

## 基础题（必做）

### 1. 五道概念题

任务卡只给出“5 道概念题”这一要求、未附题干，下面按“地址、sizeof、字节序、浮点比较、整数溢出”五个核心知识点自拟题目并作答。

**题目 1**：指针变量里存的是什么？`&` 和 `*` 分别做什么？指针类型有什么用？

**答案**：指针变量存储的是另一个对象的**内存地址**（严格说是地址值，通常就是一个无符号整数）。`&x` 是取地址运算符，得到 `x` 的地址；`*p` 是解引用运算符，按 `p` 中保存的地址访问那个对象。指针类型（如 `int*`）有两个作用：一是决定解引用时读取多少字节、如何解释这些字节（`int*` 读 4 字节，`double*` 读 8 字节）；二是决定指针算术的步长（`p + 1` 前进 `sizeof(int)` 字节）。`void*` 只保存地址、不能直接解引用，需要先转回具体类型。

**题目 2**：`sizeof` 是函数还是运算符？它在什么时候求值？对数组和指针求 `sizeof` 有何不同？

**答案**：`sizeof` 是**编译期一元运算符**，不是函数，因此不需要包含头文件，也不需要括号（`sizeof x` 合法）。除变长数组等少数情况外，它在编译期就得到常量，不产生运行期求值——程序里 `sizeof(x++)` 之后 `x` 仍然是 7，说明操作数没有被求值。对数组 `int arr[10]`，`sizeof(arr)` 是 40（整个数组）；但数组作为函数参数会退化为指针，此时 `sizeof` 得到 8（64 位指针大小），所以“求数组元素个数”只能在数组未退化的作用域内用 `sizeof(arr)/sizeof(arr[0])`。

**题目 3**：什么是字节序？大端和小端有什么区别？如何用程序判断本机字节序？

**答案**：字节序是多字节对象在内存中的字节排列顺序。**小端序**（little-endian）把最低有效字节放在最低地址，x86/x64 采用这种；**大端序**（big-endian）把最高有效字节放在最低地址，部分嵌入式处理器和网络字节序采用。例如 `0x01020304` 在小端机器上从低地址到高地址是 `04 03 02 01`，大端则是 `01 02 03 04`。判断方法：把整数 `1` 按字节读，最低地址若是 `1` 就是小端，否则大端；也可用联合体 `union { uint32_t i; unsigned char c[4]; }` 观察。

**题目 4**：为什么 `0.1 + 0.2 == 0.3` 通常为假？应该怎样比较浮点数？

**答案**：IEEE-754 二进制浮点无法精确表示 0.1、0.2、0.3 这类十进制小数，只能存最接近的二进制近似值。`0.1 + 0.2` 的舍入结果与 `0.3` 的舍入结果在最低位不同，因此 `==` 为假（本机差值为 `5.55e-17`）。正确做法是判断绝对误差或相对误差是否小于容差，例如 `std::fabs(a - b) < 1e-9`；更严谨的写法用 `std::numeric_limits<double>::epsilon()` 按数量级缩放。不要用 `==` 比较浮点，除非确实需要判断“完全相同的位模式”。

**题目 5**：有符号整数溢出和无符号整数溢出在 C++ 中分别是什么行为？

**答案**：**有符号整数溢出是未定义行为（UB）**，标准不规定结果，编译器可以假设它不会发生并据此优化，实际可能得到回绕值、也可能被优化掉。**无符号整数溢出是良定义的**，按模 2^N 回绕。因此演示溢出时应优先用 `unsigned`，或在编译时关闭优化并明确注明结果依赖实现。检测溢出可在运算前判断边界（如 `a > INT_MAX - b`），或使用编译器内建函数 `__builtin_add_overflow`。

### 2. sizeof 五个类型

**题目**：用 `sizeof` 输出至少 5 个类型的大小。

**答案**：`sizeof` 的结果类型是 `std::size_t`，本机为 8 字节。程序输出了 12 种类型/表达式，并验证了“对变量求 sizeof 不产生求值”。

```cpp
std::cout << sizeof(int) << sizeof(double) << sizeof(long long);
int arr[10];
std::cout << sizeof(arr) / sizeof(arr[0]);   // 元素个数
```

**运行结果**（`src/01_sizeof_types`）：

```text
类型                 sizeof（字节）
bool                 1
char                 1
short                2
int                  4
long                 4
long long            8
float                4
double               8
long double          16
int*（64 位指针）    8
std::size_t          8
std::string（本机）  32

int[10] 的大小 = 40 字节，元素个数 = sizeof(arr)/sizeof(arr[0]) = 10
sizeof 表达式 sizeof(ld) = 16，sizeof(1 + 2.0) = 8（double）
sizeof(x) = 4，sizeof x = 4，sizeof(int) = 4
对变量求 sizeof 不产生求值：sizeof(x++) = 4，之后 x 仍为 7
```

注意：Windows 64 位（LLP64 模型）下 `long` 仍是 4 字节，而 Linux 64 位（LP64）是 8 字节，所以 `long` 的大小不可跨平台假设。

### 3. 用 16 进制打印 &x

**题目**：打印变量的地址，使用 16 进制。

**答案**：`&x` 的类型是 `int*`，如果直接 `std::cout << &x`，会被当成 C 字符串指针输出乱码（直到遇到 `\0`）。必须先转换为 `const void*`：

```cpp
std::cout << std::hex << std::showbase
          << static_cast<const void*>(&a) << '\n';
```

程序还验证了数组相邻元素地址差等于 `sizeof(int)`。

**运行结果**（`src/02_address_hex`，地址每次运行可能不同）：

```text
&a      = 0x61fe34
&b      = 0x61fe30
&d      = 0x61fe18
&arr[0] = 0x61fe24
&arr[1] = 0x61fe28
&arr[2] = 0x61fe2c

&arr[1] - &arr[0] = 4 字节，恰好是 sizeof(int) = 4
通过指针输出 pa = 0x61fe34，*pa = 10
数组首地址 arr 与 &arr[0] 相同：0x61fe24 / 0x61fe24
```

局部变量地址的具体数值由栈布局决定，不同编译器/运行环境会变，但“相邻 int 元素相差 4 字节”“arr 与 &arr[0] 相同”这两个结论不变。

### 4. 比较 0.1 + 0.2 == 0.3

**题目**：写程序比较 `0.1 + 0.2` 与 `0.3`，解释结果。

**答案**：用 `std::setprecision(17)` 打印足够位数，才能看到双精度的真实舍入值；再分别用 `==`、绝对误差、机器 epsilon 三种方式比较。程序还对比了 `float` 的情况。

```cpp
double sum = 0.1 + 0.2;
std::cout << (sum == 0.3);                       // false
std::cout << (std::fabs(sum - 0.3) < 1e-9);      // true
```

**运行结果**（`src/03_float_compare`）：

```text
0.1        = 0.10000000000000001
0.2        = 0.20000000000000001
0.1 + 0.2  = 0.30000000000000004
0.3        = 0.29999999999999999
0.1 + 0.2 == 0.3 ? false
两者之差   = 5.5511151231257827e-17

|(0.1+0.2) - 0.3| < 1e-9 ? true
按机器精度 eps*scale*4 判定：相等

float: 0.1f + 0.2f = 0.300000012，0.3f = 0.300000012，== ? true
结论：浮点数不要用 ==，应判断差值是否小于允许误差。
```

有意思的是 `float` 版本 `0.1f + 0.2f == 0.3f` 在本机为真：这三个 `float` 的舍入误差恰好相互抵消。这是**巧合而非规律**，换一组数或换平台就可能为假，不能据此认为浮点可以放心用 `==`。

## 进阶题（熟练）

### 1. 「35! 溢出」实验

**题目**：计算 35!，观察 `int`、`unsigned long long`、`double` 的溢出情况，并用大整数给出正确值。

**答案**：

- `int` 最大 2147483647，`12! = 479001600` 仍正确，`13! = 6227020800` 已溢出。程序中 13! 显示为 1932053504，这是 GCC 8.1 在 `-O0` 下的回绕结果；标准上有符号溢出是 UB，不能依赖。
- `unsigned long long` 最大 18446744073709551615（约 1.8×10^19），`20! ≈ 2.43×10^18` 正确，`21! ≈ 5.1×10^19` 溢出回绕。
- `double` 能表示 10^308 量级，但只有约 15~16 位有效数字，35! 的末尾精度全部丢失。
- 正确值用十进制数组逐位乘：`int digits[100]` 存每一位，乘 i 时处理进位，得到 41 位的 `35!`。

```cpp
std::string big_factorial(int n) {
    int digits[100] = {1};
    int len = 1;
    for (int i = 2; i <= n; ++i) {
        int carry = 0;
        for (int j = 0; j < len; ++j) {
            int cur = digits[j] * i + carry;
            digits[j] = cur % 10;
            carry = cur / 10;
        }
        while (carry > 0) { digits[len++] = carry % 10; carry /= 10; }
    }
    // 逆序拼成字符串
}
```

**运行结果**（`src/04_factorial_overflow`）：

```text
== int 版本（32 位有符号）==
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
12! = 479001600  （12! = 479001600 仍正确）
13! = 1932053504  （INT_MAX = 2147483647，此处已溢出）
14! = 1278945280
15! = 2004310016

== unsigned long long 版本（64 位）==
20! = 2432902008176640000
21! = 14197454024290336768
22! = 17196083355034583040
20! 的精确值 = 2432902008176640000
21! 的精确值 = 51090942171709440000（已超过 2^64-1 = 18446744073709551615）

== 35! 的正确值（逐位数组计算）==
35! = 10333147966386144929666651337523200000000
35! 的位数 = 41

== double 近似 ==
35!（double）≈ 1.0333147966386144e+40（只有约 15~16 位有效数字）
```

`35!` 的正确值是 41 位整数，任何 64 位整型都装不下；这正是需要大整数库（如 Boost.Multiprecision）或数组逐位运算的场景。

### 2. 字节序查看程序

**题目**：写程序查看整数在内存中的字节排列，判断本机字节序。

**答案**：取 `uint32_t` 的地址，强转为 `unsigned char*` 后逐字节读取。`unsigned char` 是唯一可以合法别名任意对象的类型之一，不会违反严格别名规则。

```cpp
const unsigned char* p = reinterpret_cast<const unsigned char*>(&value);
for (std::size_t i = 0; i < sizeof(value); ++i)
    std::cout << static_cast<int>(p[i]) << ' ';

uint32_t one = 1;
unsigned char first = *reinterpret_cast<unsigned char*>(&one);
// first == 1 => 小端
```

**运行结果**（`src/05_endianness`）：

```text
0x01020304 = 0x01020304，内存字节（低地址 -> 高地址）：0x04 0x03 0x02 0x01 
0x12345678 = 0x12345678，内存字节（低地址 -> 高地址）：0x78 0x56 0x34 0x12 
1 = 0x00000001，内存字节（低地址 -> 高地址）：0x01 0x00 0x00 0x00 

整数 1 的最低地址字节 = 1 -> 小端序（Little Endian）
解释：x86-64 采用小端序，0x01020304 在内存中是 04 03 02 01。
```

实际意义：网络传输统一用大端（网络字节序），x86 主机发送前要 `htonl` 转换；解析二进制文件（如 BMP、PNG）时也必须按文件规定的字节序读取，不能直接 `memcpy` 成整数。

### 3. 用 -O0 vs -O2 看汇编

**题目**：同一份源码分别用 `-O0` 和 `-O2` 编译为汇编，比较差异。

**答案**：汇编生成命令（在 `src/06_optimization_asm` 下执行）：

```bash
g++ -std=c++17 -O0 -S main.cpp -o main_O0.s
g++ -std=c++17 -O2 -S main.cpp -o main_O2.s
# 也可以直接看可执行文件：objdump -d app.exe
```

**`add(int,int)` 的 -O0 汇编**（真实输出）：

```asm
_Z3addii:
	pushq	%rbp
	movq	%rsp, %rbp
	movl	%ecx, 16(%rbp)     # 第 1 个参数 a 从 ecx 存入栈
	movl	%edx, 24(%rbp)     # 第 2 个参数 b 从 edx 存入栈
	movl	16(%rbp), %edx     # 再读回 a
	movl	24(%rbp), %eax     # 读回 b
	addl	%edx, %eax         # eax = eax + edx
	popq	%rbp
	ret
```

**`add(int,int)` 的 -O2 汇编**：

```asm
_Z3addii:
	leal	(%rcx,%rdx), %eax  # eax = ecx + rdx，一条 lea 完成加法
	ret
```

对比：`-O0` 把参数先写栈再读回，保留了完整的栈帧建立/销毁，便于调试时观察变量；`-O2` 直接使用寄存器传参（Windows x64 约定前两个整型参数在 `ecx`、`edx`），用一条 `leal` 完成加法并返回，函数体只有 2 条指令。

**`sum_to(int)` 的 -O0 循环**（节选）：

```asm
	movl	$0, -4(%rbp)       # sum = 0
	movl	$1, -8(%rbp)       # i = 1
.L5:
	movl	-8(%rbp), %eax
	cmpl	16(%rbp), %eax     # i <= n ?
	jg	.L4
	movl	-8(%rbp), %eax
	addl	%eax, -4(%rbp)     # sum += i
	addl	$1, -8(%rbp)       # ++i
	jmp	.L5
.L4:
	movl	-4(%rbp), %eax
```

**`-O2` 对 `sum_to(100)` 的处理**：函数本身仍是循环，但 `main` 中的调用被内联并**常量折叠**，汇编里直接出现：

```asm
	movl	$5050, %edx        # 编译器已算出 sum_to(100) = 5050
```

分析：

1. `-O0` 的目标是“好调试”，变量都落栈，每条语句对应一段指令，所以代码长、跳转多。
2. `-O2` 做内联、常量传播、死代码消除、寄存器分配，函数调用可能完全消失。
3. 优化级别不改变程序的可观察行为（在无 UB 的前提下），但会影响性能、调试体验和二进制大小。
4. 演示有符号溢出的程序若开 `-O2`，UB 可能让结果与 `-O0` 不同，这也是“溢出实验”要注明优化选项的原因。

### 4. 捕获 NaN / INF 输出

**题目**：制造并捕获 NaN、正负无穷，输出其行为。

**答案**：用 `volatile` 变量做除数，阻止编译器把 `1.0/0.0` 在编译期折叠或报警；运行期按 IEEE-754 产生 `inf`、`-inf`、`nan`。捕获用 `std::isinf`、`std::isnan`、`std::isfinite`（位于 `<cmath>`）。

```cpp
volatile double zero = 0.0, one = 1.0;
double inf = one / zero;       // +inf
double nan = zero / zero;      // nan
std::cout << std::isinf(inf) << std::isnan(nan);
```

**运行结果**（`src/07_nan_inf`）：

```text
1.0 / 0.0   = inf
-1.0 / 0.0  = -inf
0.0 / 0.0   = nan

std::isinf(inf)     = 1
std::isnan(nan)     = 1
std::isfinite(inf)  = 0

NaN 的比较特性：
nan == nan          = 0
nan != nan          = 1
!(nan < 1) && !(nan >= 1) = 1

无穷运算：
inf + 1   = inf
inf - inf = nan
inf * 0   = nan
1 / inf   = 0

std::numeric_limits：
infinity()   = inf
quiet_NaN()  = nan
has_infinity = 1

检测到 NaN：不能参与大小比较，应先 std::isnan 判断。
检测到无穷大：可据此中止计算或报错。
```

规则总结：NaN 与任何值（包括自己）比较都为假，所以 `nan == nan` 为 false、`nan != nan` 为 true；`inf - inf`、`inf * 0` 产生 NaN；有限数除以 inf 得 0。排序/查找前应先过滤 NaN，否则比较关系不满足全序，`std::sort` 可能行为异常。

## 挑战题（拓展）

### 1. Kahan 求和减少浮点误差

**题目**：实现 Kahan 补偿求和，与朴素累加对比误差。

**答案**：朴素累加每次把新值直接加到总和上，当总和远大于增量时，增量的低位被舍入丢掉。Kahan 算法维护一个补偿量 `c`，记录本次加法丢失的低位，下次加法前先减掉：

```cpp
double sum = 0.0, c = 0.0;
for (int i = 0; i < n; ++i) {
    double y = x - c;        // 先补偿上次误差
    double t = sum + y;
    c = (t - sum) - y;       // 本次丢失的低位（误差的相反数）
    sum = t;
}
// 真值 ≈ sum - c
```

程序累加 1000 万个 0.1，数学期望是 1000000；另用经典例子 `(1e16 + 1) - 1e16` 展示朴素加法把 1 完全吃掉。

**运行结果**（`src/08_kahan_sum`）：

```text
累加次数        = 10000000
数学期望        = 1000000
朴素累加结果    = 999999.99983897537
Kahan 求和结果  = 1000000
朴素误差        = -0.00016102462541311979
Kahan 误差      = 0

经典例子 (1e16 + 1) - 1e16：
朴素结果  = 0
Kahan 补偿 = 1
```

Kahan 把误差从 1.6×10^-4 降到 0（在 double 可表示范围内）。代价是每次迭代多 4 次浮点运算，适合“大量同号数累加”的场景；若数据量更大或要求更高精度，可继续用 Neumaier 改进版或 `long double`/定点数。

### 2. 用 sizeof 输出结构体对齐

**题目**：定义几个成员相同但顺序不同的结构体，用 `sizeof`/`offsetof` 观察内存对齐。

**答案**：规则是：每个成员的偏移必须是其对齐要求的整数倍，结构体总大小必须是最大成员对齐的整数倍，中间和末尾由编译器插入填充字节。

```cpp
struct A { char c1; int i; char c2; };   // sizeof 12
struct B { int i; char c1; char c2; };   // sizeof 8
struct C { char c; double d; int i; };   // sizeof 24
```

**运行结果**（`src/09_struct_alignment`）：

```text
struct A { char; int; char; }
  sizeof = 12，alignof = 4
  offsetof(c1) = 0，offsetof(i) = 4，offsetof(c2) = 8

struct B { int; char; char; }（重排后更紧凑）
  sizeof = 8，alignof = 4
  offsetof(i) = 0，offsetof(c1) = 4，offsetof(c2) = 5

struct C { char; double; int; }
  sizeof = 24，alignof = 8
  offsetof(c) = 0，offsetof(d) = 8，offsetof(i) = 16

struct D { char; A; short; }
  sizeof = 20，alignof = 4

#pragma pack(1) 的 PackedA
  sizeof = 6，offsetof(i) = 1

结论：A 为了 int 的 4 字节对齐在 c1 后填充 3 字节，
      总大小再补齐到 4 的倍数；B 重排后只需 8 字节。
```

内存布局（`#` 表示填充）：

```text
A: [c1][# # #][i i i i][c2][# # #]                 12 字节
    0        4         8        12

B: [i i i i][c1][c2][# #]                          8 字节
    0        4   5    6

C: [c][# # # # # # #][d d d d d d d d][i i i i][# # # #]   24 字节
    0        8                        16       20

D: [tag][# # #][A: 12 字节][s s][# #]               20 字节
    0     1      4          16   18
```

注意：`offsetof` 只能用于标准布局类型，且需要 `<cstddef>`；`#pragma pack(1)` 关闭填充后 `A` 变成 6 字节，但成员可能跨缓存行/未对齐访问，在部分架构上会降低性能甚至触发异常，除非协议/文件格式要求，否则不要随意打包。

### 3. 用指针强转读写字节

**题目**：用 `unsigned char*` 读取并修改整数的各个字节，观察字节序的影响。

**答案**：`reinterpret_cast<unsigned char*>(&value)` 得到对象首字节地址。`char`/`unsigned char` 可以合法地别名任何对象（严格别名规则的例外），因此逐字节读写是安全的。修改 `bytes[0]` 等于修改小端下的最低 8 位。

```cpp
std::uint32_t value = 0x12345678u;
unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
bytes[0] = 0xAA;    // 低 8 位变为 AA
bytes[3] = 0x99;    // 高 8 位变为 99
```

**运行结果**（`src/10_pointer_byte_rw`）：

```text
初始：值 = 0x12345678，字节：78 56 34 12 
bytes[0] = 0x78（小端序下是低 8 位）
写入 bytes[0] = 0xAA 后：值 = 0x123456AA，字节：AA 56 34 12 
写入 bytes[3] = 0x99 后：值 = 0x993456AA，字节：AA 56 34 99 

字节 [78 56 34 12] 按本机字节序解释为 0x12345678
1.0f 按字节打印（IEEE-754 表示）：00 00 80 3F （1.0f 的 IEEE-754 表示为 3F800000）
```

反向拼接用 `std::memcpy` 而不是指针强转整数，避免未对齐访问与严格别名问题：

```cpp
unsigned char raw[4] = {0x78, 0x56, 0x34, 0x12};
std::uint32_t rebuilt;
std::memcpy(&rebuilt, raw, sizeof(rebuilt));   // 小端下得到 0x12345678
```

这种技巧常用于序列化/反序列化、位操作（如图形像素）、协议解析；跨平台时必须显式按字节序转换，不能假设本机是小端。

### 4. 让 AI 解释一段汇编

**题目**：选一段编译器生成的汇编，让 AI 逐行解释。

**答案**：选取 `-O2` 下的 `add` 函数（真实输出见进阶题 3）：

```asm
_Z3addii:
	leal	(%rcx,%rdx), %eax
	ret
```

逐行解释：

- `_Z3addii:`：这是 C++ 经过名称修饰（name mangling）后的符号。`_Z` 是 GCC 前缀，`3add` 表示长度 3 的函数名 `add`，`ii` 表示两个 `int` 参数。用 `c++filt _Z3addii` 可以还原为 `add(int, int)`。
- `leal (%rcx,%rdx), %eax`：`lea` 是“加载有效地址”，这里把 `rcx + rdx` 的**地址计算结果**写入 `eax`。它不访问内存，实际效果就是 `eax = ecx + edx`。编译器常用 `lea` 做加法和简单乘加，因为不占用 ALU 标志位、可与其他指令并行。`l` 后缀表示 32 位操作。
- 为什么用 `ecx`/`edx`：Windows x64 调用约定规定前四个整型/指针参数依次放在 `rcx`、`rdx`、`r8`、`r9`，返回值放在 `rax`/`eax`。所以第 1 个参数 a 在 `ecx`，第 2 个参数 b 在 `edx`。
- `ret`：返回到调用者，返回值已经在 `eax` 中。

对比 `-O0` 版本（同样真实）：

```asm
	pushq	%rbp
	movq	%rsp, %rbp
	movl	%ecx, 16(%rbp)
	movl	%edx, 24(%rbp)
	movl	16(%rbp), %edx
	movl	24(%rbp), %eax
	addl	%edx, %eax
	popq	%rbp
	ret
```

- `pushq %rbp` / `movq %rsp, %rbp`：建立栈帧，保存调用者的帧基址。
- `movl %ecx, 16(%rbp)` / `movl %edx, 24(%rbp)`：把寄存器中的两个参数写到当前栈帧的“影子空间”（Windows x64 要求调用者为前四个参数预留 32 字节），方便调试器查看。
- `movl 16(%rbp), %edx` / `movl 24(%rbp), %eax`：再从内存读回寄存器。
- `addl %edx, %eax`：`eax += edx`，结果即返回值。
- `popq %rbp` / `ret`：恢复栈帧并返回。

**总结**：`-O0` 的代码是“源码的直译”，所有变量落栈，便于单步调试；`-O2` 的代码是“语义的等价变换”，参数留在寄存器、用 `lea` 一条指令完成加法、甚至把 `sum_to(100)` 直接折叠成常量 5050。读汇编时先确认调用约定（Windows x64 用 rcx/rdx/r8/r9），再区分“真正访问内存”的指令（`mov`）和“只算地址”的指令（`lea`），就能快速还原高级语言语义。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_sizeof_types` | 基础题 2 | 12 种类型/表达式的 sizeof 与不求值验证 |
| `src/02_address_hex` | 基础题 3 | 16 进制打印变量、数组元素地址及差值 |
| `src/03_float_compare` | 基础题 4 | 0.1+0.2 与 0.3 的三种比较方式、float 对照 |
| `src/04_factorial_overflow` | 进阶题 1 | int/unsigned long long/double 溢出与 41 位大整数 |
| `src/05_endianness` | 进阶题 2 | 逐字节查看 0x01020304 并判定小端 |
| `src/06_optimization_asm` | 进阶题 3 | 供 -O0/-O2 生成汇编对比的源程序 |
| `src/07_nan_inf` | 进阶题 4 | 制造并捕获 inf/-inf/nan，验证比较规则 |
| `src/08_kahan_sum` | 挑战题 1 | 1000 万次累加的朴素 vs Kahan 误差对比 |
| `src/09_struct_alignment` | 挑战题 2 | sizeof/offsetof 观察填充、重排与 pack(1) |
| `src/10_pointer_byte_rw` | 挑战题 3 | 字节指针读写整数、memcpy 反向拼接、float 位模式 |

# 第一次课后作业：inline 基础与优化对比

> 题目见 [题目.png](题目.png)。

本次作业覆盖任务卡的三档内容：L1 的 inline 概念、改写 max/min/gcd、`-O0`/`-O2` 汇编对比与头文件 inline 验证；L2 的 1 亿次求和性能测、函数调用/inline/宏对比、constexpr 替代版与平台字宽验证；L3 的热点分析、函子内联、GCC 编译报告阅读和 AI/手写 benchmark 对比。

环境：Windows 11 + MinGW-w64 GCC 8.1.0，`-std=c++17`。源码为 UTF-8，编译统一加 `-fexec-charset=GBK`；README 中的中文输出是程序真实输出经 `iconv -f GBK -t UTF-8` 转码后的结果。

## 基础题（必做）

### 1. 四道 inline 概念题

**概念题 1：`inline` 关键字到底起什么作用？它一定能保证函数被内联展开吗？**

`inline` 有两个作用。第一是**语义/链接作用**：允许在头文件中定义函数，并被多个翻译单元包含而不违反“单一定义规则”（ODR），链接器会把多个相同的定义合并成一份。第二是**优化建议**：提示编译器“这个函数体很小、调用频繁，优先在调用点展开”。

但 `inline` **不是强制命令**。C++ 标准只要求编译器正确处理 inline 函数的链接语义，是否真正展开由编译器根据优化级别、函数大小、递归、取地址等因素决定。GCC 在 `-O0` 下通常不做内联，即使函数写了 `inline`；到 `-O2` 才会积极内联。反过来，没有写 `inline` 的短函数在 `-O2` 下也可能被内联。因此不能把 `inline` 当作性能的保证，只能当作建议。

**概念题 2：内联函数与宏 `#define` 相比有哪些优点？**

1. **有类型检查**：inline 函数遵循重载解析和类型转换规则，宏只是文本替换，参数类型错误往往在很晚才暴露。
2. **避免二次求值**：`#define SQUARE(x) ((x)*(x))` 在 `SQUARE(i++)` 中会把 `i++` 执行两次；inline 函数的参数只求值一次。
3. **作用域与调试友好**：inline 函数有正常的作用域、命名空间和调试信息；宏没有作用域，调试器里也看不到“宏调用栈”。
4. **支持重载、默认参数、模板、成员函数**：宏做不到这些。
5. **避免括号陷阱**：宏必须到处加括号，稍不注意就出现 `SQUARE(a+b)` 展开成 `a+b*a+b` 的错误；函数调用天然以参数为单位。
6. **可预测的副作用顺序**：函数参数的求值规则由语言规定，宏展开后的表达式则可能打乱运算顺序。

宏的优势只剩“预处理阶段无条件展开、完全没有调用开销”，但这种优势在现代编译器的 `-O2` 面前通常不再明显。

**概念题 3：为什么 inline 函数的定义通常放在头文件中？多个源文件包含同一头文件会不会重复定义？**

因为编译器要在调用点展开函数，必须**在当前翻译单元看到函数定义**，只有声明是不够的。把定义放在头文件里，每个包含该头文件的 `.cpp` 都能获得完整定义，从而具备展开条件。

多个翻译单元包含同一个头文件时，每个 `.cpp` 里确实都有一份 inline 函数的定义，但 `inline` 函数具有外部链接，标准允许它在多个翻译单元中出现**完全相同**的定义，链接器会把它们合并为一份（通常通过 COMDAT 段实现）。所以不会报 multiple definition。前提是各翻译单元看到的定义必须逐 token 相同；如果两个头文件里的“同名 inline 函数”定义不同，程序仍然是 ill-formed，而且链接器不一定会报错，属于很难查的 ODR 违规。C++17 起还可以用 `inline` 修饰变量，解决头文件中全局变量重复定义的问题。

**概念题 4：内联函数有什么代价？哪些函数不适合声明为 inline？**

代价主要有：

- **代码膨胀**：每个调用点都复制一份函数体，调用点很多时目标文件会变大，指令缓存（I-cache）命中率下降，反而可能变慢。
- **编译依赖和重编译**：定义放在头文件里，函数体一改，所有包含该头文件的源文件都要重新编译。
- **调试困难**：展开后断点、单步和调用栈可能不符合直觉。
- **不一定成功**：编译器可以不采纳 inline 建议，写了也白写。

不适合 inline 的情况：函数体很大（几十行以上）、递归函数、包含复杂循环或异常处理的函数、虚函数（通过基类指针调用时通常无法在编译期确定目标）、需要取地址并依赖唯一函数体的函数、以及调用次数很少的函数。工程上通常只对“短小、频繁调用、无复杂控制流”的访问器、比较器、简单数学函数使用 inline，并且优先相信 `-O2` 的自动内联，而不是手工到处加 `inline`。

### 2. 用 inline 改写 max / min / gcd

程序在 [`src/01_inline_max_min_gcd/main.cpp`](src/01_inline_max_min_gcd/main.cpp)。核心代码：

```cpp
inline int imax(int a, int b) { return a > b ? a : b; }
inline int imin(int a, int b) { return a < b ? a : b; }

inline int igcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}
```

`imax`/`imin` 用条件运算符写成单表达式，函数体极短，是典型的内联候选。`igcd` 是欧几里得算法，先对负数取绝对值，保证 `igcd(-48, 18)` 也能得到正的 6；当 `b == 0` 时 `a` 就是最大公约数。

**运行结果**（`src/01_inline_max_min_gcd`）：

```text
imax(3, 7)      = 7
imin(3, 7)      = 3
imax(-5, -9)    = -5
imin(-5, -9)    = -9
igcd(1071, 462) = 21
igcd(48, 18)    = 6
igcd(17, 5)     = 1
igcd(-48, 18)   = 6
```

说明：这组结果与是否内联无关，内联只影响生成代码的形式，不改变语义。下一节用汇编验证 `inline` 在 `-O0` 和 `-O2` 下的不同处理。

### 3. 对比 `-O0` 与 `-O2` 的汇编

程序在 [`src/02_asm_compare/main.cpp`](src/02_asm_compare/main.cpp)，只保留一个 `imax` 和一个调用它的 `caller`，方便观察：

```cpp
inline int imax(int a, int b) { return a > b ? a : b; }
int caller(int a, int b) { return imax(a, b) + 1; }
int main() { std::cout << "caller(3, 7) = " << caller(3, 7) << '\n'; }
```

生成汇编：

```bash
g++ -std=c++17 -O0 -S main.cpp -o inline_O0.s
g++ -std=c++17 -O2 -S main.cpp -o inline_O2.s
```

完整的两个汇编文件保存在 [`src/02_asm_compare/inline_O0.s`](src/02_asm_compare/inline_O0.s) 和 [`src/02_asm_compare/inline_O2.s`](src/02_asm_compare/inline_O2.s)。下面是 `caller` 的关键片段。

`-O0`（AT&T 语法）：

```asm
_Z6callerii:
    pushq   %rbp
    movq    %rsp, %rbp
    subq    $32, %rsp
    movl    %ecx, 16(%rbp)
    movl    %edx, 24(%rbp)
    movl    24(%rbp), %eax
    movl    %eax, %edx
    movl    16(%rbp), %ecx
    call    _Z4imaxii          # 仍然是一次真实函数调用
    addl    $1, %eax
    addq    $32, %rsp
    popq    %rbp
    ret
```

`-O2`：

```asm
_Z6callerii:
    .seh_endprologue
    cmpl    %edx, %ecx         # 比较 a 和 b
    cmovl   %edx, %ecx         # 条件传送，相当于 max
    leal    1(%rcx), %eax      # 返回值 + 1
    ret
```

对比结论：

1. `-O0` 下 `caller` 把参数压栈后执行 `call _Z4imaxii`，`inline` 关键字完全没起作用；这说明 `inline` 只是建议，`-O0` 默认不展开。
2. `-O2` 下函数调用消失，`imax` 被展开成 `cmpl` + `cmovl`，连分支都省成了条件传送指令，`caller` 只剩 4 条有效指令。
3. `-O2` 的 `main` 中，编译器进一步把 `caller(3, 7)` 算成常量 8，直接 `movl $8, %edx` 后输出；这就是常量传播与内联叠加的效果。
4. 内联并不只是“省一次 call”，它让编译器看到函数体后能做常量传播、公共子表达式消除、向量化等后续优化，这才是性能收益的主要来源。

**运行结果**（`src/02_asm_compare`）：

```text
caller(3, 7) = 8
```

### 4. 验证头文件中的 inline

程序在 [`src/03_header_inline/`](src/03_header_inline/)。`inline_math.h` 中定义了 `imax`、`imin`、`igcd` 三个 inline 函数；`user_a.cpp` 和 `user_b.cpp` 都 `#include "inline_math.h"`，并各自返回 `&imax` 的地址；`main.cpp` 比较两个地址是否相同。

关键点：

- `imax` 的**定义**在头文件中，两个翻译单元都能看到函数体，满足内联前提。
- 两个 `.cpp` 各自生成一份 `imax` 的弱符号（COMDAT），链接器合并后只保留一份，所以不会出现 multiple definition。
- 对 inline 函数取地址会强制生成一份 out-of-line 实体，但标准保证所有翻译单元取到的是**同一个地址**。

**运行结果**（`src/03_header_inline`）：

```text
use_a(12, 8) = 16
use_b(12, 8) = 12
imax address in A = 0x402ee0
imax address in B = 0x402ee0
same address      = yes
```

`use_a(12, 8) = imax(12,8) + igcd(12,8) = 12 + 4 = 16`；`use_b(12, 8) = imin(12,8) + igcd(12,8) = 8 + 4 = 12`。两个翻译单元取到的 `imax` 地址完全相同，证明头文件 inline 的定义被正确合并。

反例：如果把 `imax` 的 `inline` 去掉，头文件中的普通函数定义会被两个 `.cpp` 各编译一份，链接阶段就会报 `multiple definition of 'imax(int, int)'`。这正是“头文件里放函数定义必须加 inline”的原因。

## 进阶题（熟练）

### 1. OJ 性能测：循环 1 亿次求和

程序在 [`src/04_benchmark/main.cpp`](src/04_benchmark/main.cpp)。测试目标是 `sum += i * 2 + seed`，`i` 从 1 到 100000000，分别用四种写法完成：

| 写法 | 实现方式 |
| --- | --- |
| 函数调用 | `__attribute__((noinline)) long long step_func(...)`，强制保留真实调用 |
| inline | `inline long long step_inline(...)`，是否展开交给编译器 |
| 宏 | `#define STEP_MACRO(x, seed) ((x) * 2 + (seed))`，预处理阶段文本替换 |
| constexpr | `constexpr long long step_constexpr(...)`，可编译期求值 |

测量细节：每个变体跑 3 次取最小值；`seed` 从 `volatile` 变量读入，防止编译器把整个求和折叠成常量；结果写入全局 `volatile` 变量 `g_sink`，防止循环被整体删除。所有变体的 checksum 必须相同，作为正确性校验。

**运行结果（默认 `-O0`，题目要求的编译命令）**（`src/04_benchmark`）：

```text
N = 100000000, seed = 12345, best of 3 runs
---------------------------------------------------------
function call       131.83 ms  checksum=10001234600000000
inline              134.81 ms  checksum=10001234600000000
macro               135.56 ms  checksum=10001234600000000
constexpr           134.81 ms  checksum=10001234600000000
---------------------------------------------------------
sink = 10001234600000000
```

`-O0` 下四种写法几乎一样（131～136 ms，差异在测量噪声范围内）。原因是 GCC 在 `-O0` 不内联，`inline` 和 `constexpr` 函数仍然按普通函数调用处理；宏虽然展开了，但循环本身的取指、访存和加法开销占主导，省下的一次 call 不足以拉开差距。

为了观察优化后的差异，又用 `-O1` 和 `-O2` 各编译运行了一次（同一份源码）：

```text
# g++ -O1
function call        25.38 ms  checksum=10001234600000000
inline               19.36 ms  checksum=10001234600000000
macro                19.31 ms  checksum=10001234600000000
constexpr            19.34 ms  checksum=10001234600000000
```

```text
# g++ -O2
function call        25.75 ms  checksum=10001234600000000
inline                0.00 ms  checksum=10001234600000000
macro                 0.00 ms  checksum=10001234600000000
constexpr             0.00 ms  checksum=10001234600000000
```

结论：

1. `-O1` 已经会内联 `inline`/`constexpr` 函数，三者比强制不内联的函数调用快约 6 ms，这就是省掉 1 亿次 call/ret 以及参数传递的收益。
2. `-O2` 下编译器进一步把等差数列求和识别出来并折叠/向量化，耗时低于毫秒计时器的分辨率，所以显示 `0.00 ms`；这并不表示“inline 比宏快多少”，而是说明**优化器一旦看穿循环，四种写法的差距就失去意义**。
3. 真正决定性能的是优化级别和编译器能否看到函数体，而不是源码里有没有写 `inline`。
4. 宏版本没有类型检查、没有作用域，`STEP_MACRO(i++, seed)` 这类写法还会二次求值；在本例中宏并不比 inline 快，工程上应优先用 inline/constexpr 函数而不是宏。

### 2. 对比函数调用 / inline / 宏

三种方式的本质区别：

- **函数调用**：有独立的函数实体，参数通过寄存器/栈传递，执行 `call`/`ret`。优点是代码只有一份、可调试、可递归；缺点是有调用开销，且编译器在跨翻译单元时可能看不到函数体，无法进一步优化。本例用 `noinline` 强制保留这种开销，作为基线。
- **inline 函数**：语义上仍是函数，有类型检查、作用域、重载；编译器可以选择在调用点展开，也可以不展开。展开后没有 `call`/`ret`，还能继续做常量传播、公共子表达式消除、向量化。
- **宏**：预处理阶段无条件文本替换，完全没有函数调用开销，但也没有类型检查、作用域、调试信息；参数若带副作用会被多次求值，运算符优先级也容易出错。宏适合做条件编译、日志开关、头文件保护等“预处理级”工作，不适合替代普通函数。

从上面的实测看：`-O0` 三者接近；`-O1` 起 inline/宏/constexpr 明显快于强制函数调用；`-O2` 把循环整体优化后，源码写法不再是瓶颈。实际工程中应写清晰的 inline/constexpr 函数，把“是否展开”交给优化器。

### 3. 写 constexpr 替代版

程序在 [`src/05_constexpr_version/main.cpp`](src/05_constexpr_version/main.cpp)。`constexpr` 函数在参数是常量表达式时会在编译期求值；参数是运行期变量时，退化成普通函数调用。C++14 起 `constexpr` 函数体允许局部变量、循环和分支，所以 `cgcd` 可以直接写 `while` 循环。

```cpp
constexpr int cmax(int a, int b) { return a > b ? a : b; }
constexpr int cmin(int a, int b) { return a < b ? a : b; }

constexpr int cgcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static_assert(cmax(3, 5) == 5, "cmax should be evaluated at compile time");
static_assert(cmin(3, 5) == 3, "cmin should be evaluated at compile time");
static_assert(cgcd(1071, 462) == 21, "cgcd should be evaluated at compile time");
```

`static_assert` 的条件必须是编译期常量表达式。如果 `cgcd` 没有在编译期求值，这三行会直接编译失败，因此它们既是测试也是“编译期求值”的证据。`constexpr` 函数还隐含 `inline`，可以安全地放在头文件中被多个翻译单元包含。

**运行结果**（`src/05_constexpr_version`）：

```text
compile-time cmax(3, 5)      = 5
compile-time cgcd(1071, 462) = 21
run-time cmin(a, b)          = 18
run-time cgcd(a, b)          = 6
sizeof(compile_time_max)     = 4 byte(s)
```

说明：前两行来自 `constexpr` 变量，值在编译期确定；后两行把运行期变量 `a`、`b` 传进去，函数在运行期执行，但语义与普通函数完全一致。`constexpr` 替代 `inline` 的好处是“能编译期算的就编译期算”，代价是函数体必须满足 constexpr 的限制（不能有未定义行为、不能调用非 constexpr 函数等）。

### 4. 平台/字宽验证差异（任务卡中的 “LIKWIDTH”）

任务卡这一条写作 “LIKWIDTH 平台验证差异”。`LIKWIDTH` 不是 C++ 标准术语，本作业按“**平台 + 字宽（width）验证差异**”理解：用预定义宏和 `sizeof` 验证同一份源码在 Windows/MinGW 与 Linux/x86-64 上的类型宽度、数据模型和内联行为差异。如果原意是某个特定平台/工具，本节的验证方法同样适用。

程序在 [`src/06_platform_width/main.cpp`](src/06_platform_width/main.cpp)，输出本机的编译器版本、平台宏、`__cplusplus` 以及各类型宽度。

**运行结果**（`src/06_platform_width`）：

```text
=== compiler ===
GCC 8.1.0

=== platform macros ===
_WIN32 is defined
__x86_64__ is defined
__cplusplus = 201703

=== type width ===
CHAR_BIT                 = 8
sizeof(short)            = 2
sizeof(int)              = 4
sizeof(long)             = 4
sizeof(long long)        = 8
sizeof(void*)            = 8
sizeof(std::size_t)      = 8
sizeof(long double)      = 16

=== data model hint ===
sizeof(long) == sizeof(void*)? no
Windows x64 通常为 LLP64（long 4 字节），Linux x64 通常为 LP64（long 8 字节）。
```

差异说明：

1. **数据模型不同**：Windows x64 采用 LLP64，`long` 仍是 4 字节，只有 `long long` 和指针是 8 字节；Linux x86-64 采用 LP64，`long` 和指针都是 8 字节。所以 `sizeof(long)` 在本机是 4，在 Linux 上通常是 8。跨平台代码若需要“指针宽度”的整数，应使用 `std::size_t`、`std::intptr_t`、`std::uintptr_t`，不要用 `long`。
2. **`long double` 宽度不同**：本机 MinGW 是 16 字节（80 位扩展精度，按 16 字节对齐存储），MSVC 的 `long double` 与 `double` 同为 8 字节，ARM 平台又可能不同。涉及高精度计算时不能假设 `long double` 的精度。
3. **`__cplusplus` 的值**：`-std=c++17` 下为 `201703L`；MSVC 默认可能不定义或定义成旧值，需要加 `/Zc:__cplusplus` 才准确。
4. **inline 的方言差异**：标准 `inline` 在 GCC 和 MSVC 中都只是建议；GCC 可用 `__attribute__((always_inline))` 强制，MSVC 用 `__forceinline`。这些是编译器扩展，不可移植。标准 C++ 不提供“强制内联”的语法。
5. **平台宏**：本机定义了 `_WIN32` 和 `__x86_64__`，没有 `__linux__`；Linux 上则相反。跨平台代码可以用这些宏做条件编译，但不要把宏当成运行时判断，编译期分支只对当前目标平台生效。

## 挑战题（拓展）

### 1. 用 perf / VTune 分析热点

**工具可用性**：本机是 Windows + MinGW，没有 Linux 的 `perf`；Intel VTune 可以安装在 Windows 上，但本机未安装。因此实际热点分析使用 MinGW 自带的 `gprof`，它通过 `-pg` 插桩和采样给出函数级耗时，足以完成“找热点”的任务。

Linux 上 `perf` 的典型用法（供以后在服务器上复现）：

```bash
g++ -std=c++17 -O2 -g main.cpp -o app
perf stat ./app                 # 总周期、指令数、cache miss、分支预测失败
perf record -g ./app            # 采样并记录调用图
perf report                     # 交互式查看热点函数
```

VTune 的典型用法：

```bash
vtune -collect hotspots -result-dir r001 ./app
vtune -report hotspots -result-dir r001
```

本机的 gprof 验证程序在 [`src/07_profiling_demo/main.cpp`](src/07_profiling_demo/main.cpp)。`hot()` 做 1 亿次 `i * 2 + 1` 累加，`cold()` 只做 200 万次 `i` 累加，两者都用 `noinline` 防止被优化掉；循环次数从 `volatile` 变量读入，防止编译器把循环折叠成公式。

**运行结果**（`src/07_profiling_demo`）：

```text
hot(100000000)  = 10000000000000000
cold(2000000) = 1999999000000
sink           = 10001999999000000
```

用 `-O2 -pg` 编译并运行后，`gprof app_pg.exe gmon.out` 的 flat profile：

```text
Flat profile:

Each sample counts as 0.01 seconds.
  %   cumulative   self              self     total
 time   seconds   seconds    calls  ms/call  ms/call  name
100.00      0.02     0.02        1    20.00    20.00  hot(long long)
  0.00      0.02     0.00        5     0.00     0.00  std::char_traits<char>::length(char const*)
  0.00      0.02     0.00        1     0.00     0.00  cold(long long)
```

分析：

- `hot()` 占总采样时间的 100%，是绝对热点；`cold()` 因为规模小两个数量级，采样不到时间。
- gprof 的第一行 `BFD: Dwarf Error: Could not find abbrev number 3926.` 是 MinGW 的 gprof 读取 DWARF 调试信息时的已知无害警告，不影响 flat profile 的统计。
- 优化方向：如果 `hot()` 是真实业务代码，应优先减少它的循环次数、改善访存局部性、尝试向量化；`cold()` 不值得优化。
- `perf`/VTune 能看到 cache miss、分支预测失败、指令级并行等 gprof 看不到的指标，但“先找热点、再优化热点”的方法是一样的。

### 2. 把函子函数内联

程序在 [`src/08_functor_inline/main.cpp`](src/08_functor_inline/main.cpp)。用 `std::sort` 对 40 万个随机整数降序排序，比较三种比较器：

```cpp
struct GreaterFunctor {
    bool operator()(int a, int b) const { return a > b; }
};

bool greater_function(int a, int b) { return a > b; }
std::function<bool(int, int)> fn = greater_function;
```

`GreaterFunctor::operator()` 定义在类内，**隐式 inline**；`std::sort` 是模板，比较器类型在编译期已知，`-O2` 下 `operator()` 会被展开到排序内层循环中。函数指针需要通过指针间接调用，编译器一般不敢内联（除非能证明目标唯一）；`std::function` 有类型擦除和间接调用，开销更大。

**运行结果（默认 `-O0`）**（`src/08_functor_inline`）：

```text
data size = 400000, best of 3 runs
inline functor               60.66 ms
function pointer             62.04 ms
std::function               110.78 ms
all results sorted descending: yes
```

**运行结果（`-O2`）**：

```text
data size = 400000, best of 3 runs
inline functor               18.37 ms
function pointer             24.81 ms
std::function               29.42 ms
all results sorted descending: yes
```

结论：`-O0` 下三者差距较小，因为 `std::sort` 内部对比较器的调用在 `-O0` 也没有完全展开，`std::function` 的类型擦除开销仍然明显；`-O2` 下函子版本最快（18.37 ms），函数指针次之（24.81 ms），`std::function` 最慢（29.42 ms）。这和“把函子函数内联”的预期一致：**比较器类型在编译期可见、`operator()` 是 inline 的，优化器才能把它展开并进一步内联到排序循环里**。如果性能敏感，优先用无状态函子或 lambda，而不是 `std::function`。

### 3. 阅读 GCC 编译报告

程序在 [`src/09_gcc_report/main.cpp`](src/09_gcc_report/main.cpp)：

```cpp
inline int square(int x) { return x * x; }
__attribute__((noinline)) int slow(int x) { volatile int t = x; return t * t; }
int caller(int x) { return square(x) + slow(x); }
int main() { std::cout << "caller(5) = " << caller(5) << '\n'; }
```

生成报告：

```bash
g++ -std=c++17 -O2 -fdump-tree-all main.cpp -o app.exe
g++ -std=c++17 -O2 -ftime-report main.cpp -o app.exe
```

注意：本机 GCC 8.1 **不支持** `-fdump-tree-inline`，直接写会报：

```text
cc1plus.exe: error: unrecognized command line option '-fdump-tree-inline'
```

应使用 `-fdump-tree-all`，然后在生成的文件中查看 `*.einline`（内联决策）和 `*.optimized`（最终优化结果）。

`main.cpp.*t.einline` 中的实际记录：

```text
Considering inline candidate int square(int).
 Inlining int square(int) into int caller(int).
```

`main.cpp.*t.optimized` 中的 `caller`：

```gimple
;; Function caller (_Z6calleri, funcdef_no=1903, decl_uid=42937, cgraph_uid=641, symbol_order=1089)

caller (int x)
{
  int _1;
  int _4;
  int _6;

  <bb 2> [local count: 1073741825]:
  _4 = x_3(D) * x_3(D);
  _1 = slow (x_3(D));
  _6 = _1 + _4;
  return _6;

}
```

解读：

1. `einline` 明确写出 `square` 是内联候选，并且被内联进 `caller`；`square` 的函数体在最终代码中消失，`caller` 里直接出现 `x * x`。
2. `slow` 因为标了 `__attribute__((noinline))`，在 `optimized` 里仍然是一次 `slow(x)` 调用，没有被展开。这证明 `noinline` 可以稳定地构造“函数调用”基线，也说明 `inline`/`noinline` 都是给编译器的指令，最终以优化器的决策为准。
3. `-ftime-report` 输出各编译阶段的耗时和内存，例如：

```text
 phase setup                        :   0.00 (  2%)    1415 kB (  3%)
 phase parsing                      :   0.09 ( 80%)   34752 kB ( 85%)
 phase lang. deferred               :   0.01 (  9%)    3993 kB ( 10%)
 phase opt and generate             :   0.01 (  9%)     785 kB (  2%)
```

对这个小程序，解析阶段占比最大，优化阶段很快；对大型模板工程，`phase opt and generate` 往往会成为编译时间的主要部分。阅读编译报告的意义在于：不要凭感觉猜“有没有内联”，而是让编译器把决策打印出来。

**运行结果**（`src/09_gcc_report`）：

```text
caller(5) = 50
```

### 4. 让 AI 帮你写 benchmark（AI 版 vs 手写版）

两份实现分别放在 [`src/10_benchmark_ai`](src/10_benchmark_ai) 和 [`src/11_benchmark_hand`](src/11_benchmark_hand)，都测 5000 万次求和，比较函数调用、inline、宏三种写法。选择 5000 万次而不是 1 亿次，是为了控制两次重复演示的总时间；L2 的主基准仍然严格使用 1 亿次。

**AI 版**（`src/10_benchmark_ai`）的设计：

- 用 `template <typename Fn> Result benchmark(std::string_view, Fn&& body)` 把“计时 + 多样本统计”抽象出来；
- 每个用例是一个 lambda，**整个循环写在 lambda 内部**，所以 lambda 只调用一次，不会把每轮迭代的调用开销混进测量；
- 记录最小值、均值、标准差和 checksum，用 `std::array` 和表格输出；
- 使用 `std::string_view`、`constexpr`、`std::accumulate` 等现代 C++ 设施。

AI 版 `-O0` 输出：

```text
iterations = 50000000, samples = 3
variant              min(ms)    mean(ms)      sd(ms)            checksum
------------------------------------------------------------------------
function call          73.45       73.69        0.19    2500617300000000
inline                 73.67       73.74        0.08    2500617300000000
macro                  71.75       73.34        1.12    2500617300000000
```

AI 版 `-O2` 输出：

```text
iterations = 50000000, samples = 3
variant              min(ms)    mean(ms)      sd(ms)            checksum
------------------------------------------------------------------------
function call          12.76       13.14        0.36    2500617300000000
inline                  0.00        0.00        0.00    2500617300000000
macro                   0.00        0.00        0.00    2500617300000000
```

**手写版**（`src/11_benchmark_hand`）的设计：

- 不抽象计时框架，`sum_call`、`sum_inline`、`sum_macro` 三个函数各写一遍完整循环；
- `measure` 接受函数指针，每个样本只调用一次，计时逻辑一目了然；
- 输出三行结果和“checksum 是否一致”的检查。

手写版 `-O0` 输出：

```text
N = 50000000, best of 3 runs
function call : 71.73 ms, checksum = 2500617300000000
inline        : 71.91 ms, checksum = 2500617300000000
macro         : 66.76 ms, checksum = 2500617300000000
all checksums equal: yes
```

手写版 `-O2` 输出：

```text
N = 50000000, best of 3 runs
function call : 12.95 ms, checksum = 2500617300000000
inline        : 0.00 ms, checksum = 2500617300000000
macro         : 0.00 ms, checksum = 2500617300000000
all checksums equal: yes
```

**风格与质量对比**：

| 维度 | AI 版 | 手写版 |
| --- | --- | --- |
| 抽象程度 | 高：模板计时器 + 结果结构体，新增用例只需加一个 lambda | 低：每个用例一个函数，计时器只接受函数指针 |
| 可读性 | 表头、统计量清晰，但要多跳一层模板才能看懂“到底计了什么” | 一眼看到循环和计时边界，适合初学者核对 |
| 正确性 | 三个用例 checksum 一致；计时循环在 lambda 内，测量边界正确 | 三个用例 checksum 一致；函数指针只在每次样本调用一次，开销很小 |
| 可扩展性 | 好：增加样本数、增加用例都容易 | 一般：增加用例要复制粘贴循环 |
| 潜在坑 | 模板/lambda 对初学者不直观；`std::string_view` 需要 C++17；若把循环写在 lambda 外，lambda 每轮调用会污染测量 | 代码重复；函数指针会阻止 `sum_*` 被内联，但这只影响每次样本一次，不影响循环内部 |
| 实测一致性 | `-O0` 三者接近，`-O2` 函数调用明显慢、其余被优化到 0.00 ms | 同样的趋势，数值与 AI 版接近 |

两份实现的结论一致：`-O0` 下三种写法差异在噪声范围内，`-O2` 下函数调用仍有 12～13 ms，而 inline/宏被内联并进一步优化到计时器分辨率以下。AI 版胜在结构和统计信息，手写版胜在直观、易审计；如果只是课堂演示，手写版更容易讲清楚，如果是长期维护的 benchmark 工具，AI 版的抽象更合适。两者都必须保留 checksum 校验，否则“跑得快”可能只是编译器把计算删掉了。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_inline_max_min_gcd` | 基础题 2 | inline 改写 max/min/gcd，输出 8 组结果 |
| `src/02_asm_compare` | 基础题 3 | 生成 `inline_O0.s` / `inline_O2.s`，对比 call 与 cmov |
| `src/03_header_inline` | 基础题 4 | 三个翻译单元共用头文件 inline 函数，验证地址一致 |
| `src/04_benchmark` | 进阶题 1、2 | 1 亿次求和，函数调用/inline/宏/constexpr 四路对比 |
| `src/05_constexpr_version` | 进阶题 3 | constexpr max/min/gcd + static_assert |
| `src/06_platform_width` | 进阶题 4 | 平台宏、类型宽度、LLP64/LP64 差异 |
| `src/07_profiling_demo` | 挑战题 1 | hot/cold 函数 + gprof 热点分析 |
| `src/08_functor_inline` | 挑战题 2 | 函子/函数指针/std::function 排序性能对比 |
| `src/09_gcc_report` | 挑战题 3 | `-fdump-tree-all` 与 `-ftime-report` 报告解读 |
| `src/10_benchmark_ai` | 挑战题 4 | AI 风格 benchmark（模板 + 统计） |
| `src/11_benchmark_hand` | 挑战题 4 | 手写 benchmark（显式循环 + 函数指针计时） |

## 编译与验证

全部 11 个目录均用题目要求的命令编译并运行通过：

```bash
cd src/01_inline_max_min_gcd
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

其中 `03_header_inline` 是多文件题目，`*.cpp` 会一次编译 `main.cpp`、`user_a.cpp`、`user_b.cpp`；`02_asm_compare` 额外保存了 `-O0`/`-O2` 的汇编文件，`04_benchmark`、`08_functor_inline`、`10_benchmark_ai`、`11_benchmark_hand` 还额外用 `-O1` 和/或 `-O2` 编译验证了优化后的差异。所有程序均无编译警告，checksum 校验一致。

# 第 15 次课后作业：多文件结构与预处理

> 题目见 [题目.png](题目.png)。

本次作业从工程组织角度出发：先说明 `.h` / `.cpp` / `main.cpp` 三件套与 `#include` 搜索规则，
再讨论头文件卫士、宏与 const 的差异、类函数宏的陷阱，最后用跨平台 Socket 头、
`MAX(a++, b++)` 和 `constexpr` 做上机验证。

## 基础题（必会）

### 1. C++ 三件套文件结构：`.h` / `.cpp` / `main.cpp`

**题目**：说明一个 C++ 工程中头文件、实现文件和主程序各自的职责。

**答案**：C++ 采用“声明与定义分离 + 分别编译 + 链接”的模型，典型三件套如下：

| 文件 | 放什么 | 不放什么 |
| --- | --- | --- |
| `xxx.h` 头文件 | 类定义、函数声明、`extern` 变量声明、模板、`inline` 函数、常量、类型别名、宏 | 普通函数/变量的定义（会导致多重定义）、`using namespace`、实现细节 |
| `xxx.cpp` 实现文件 | 包含自己的 `xxx.h`，给出成员函数、普通函数的定义，内部辅助函数 | 头文件卫士之外的重复声明 |
| `main.cpp` 主程序 | `#include` 需要的头文件，写 `main` 并调用接口 | 其他模块的实现 |

编译链接过程：

```text
point.h ──┬──> point.cpp ──编译──> point.o ──┐
          └──> main.cpp  ──编译──> main.o  ──┴──链接──> app.exe
```

- 每个 `.cpp` 是独立翻译单元，编译器只看得到它包含的头文件；
- 头文件用 `#ifndef/#define/#endif` 防止同一翻译单元内重复展开；
- 链接器负责把 `main.o` 中对 `Point::distanceTo` 的引用与 `point.o` 中的定义对上；
- 头文件中可以放 `inline` 函数和模板，因为它们需要在每个使用它们的翻译单元中可见；
- 普通函数定义若写进头文件，被两个 `.cpp` 包含后链接器会报 `multiple definition`
  （除非加 `inline`）。

本作业 `src/01_three_files` 就是标准三件套：`point.h` 声明 `Point`，
`point.cpp` 实现，`main.cpp` 调用。

**运行结果**（`src/01_three_files`）：

```text
p = (3.00, 4.00)
q = (0.00, 0.00)
p 到 q 的距离 = 5.00
p 移动后 = (4.00, 3.00)
移动后 p 到 q 的距离 = 5.00
```

说明：`main.cpp` 只包含 `point.h`，并不知道 `Point` 的实现细节；
三个文件一起编译链接后，`distanceTo`、`move` 等符号才被解析。

### 2. `#include <...>` 与 `#include "..."` 的搜索顺序

**题目**：比较两种 include 写法的查找路径。

**答案**：

- `#include "xxx.h"`（双引号）：优先在**当前源文件所在目录**查找；
  找不到再按 `-I` 指定的目录、系统目录依次查找。
- `#include <xxx.h>`（尖括号）：直接在**系统/编译器标准包含目录**和 `-I` 目录中查找，
  通常不搜索当前源文件目录。

GCC/Clang 的大致顺序：

```text
"..."：当前文件目录 → -iquote 目录 → -I 目录 → 系统目录
<...>：-I 目录 → 系统目录（/usr/include、MinGW 的 include 等）
```

MSVC 的顺序略有差异：双引号先搜当前目录，再搜附加包含目录，最后系统目录；
尖括号先搜附加包含目录，再系统目录。

实践建议：

- **自己工程的头文件用双引号**，如 `#include "point.h"`；
- **标准库/第三方库用尖括号**，如 `#include <iostream>`、`#include <sys/socket.h>`；
- 不要依赖“当前工作目录”，GCC 搜的是**被编译源文件所在目录**，不是运行程序时的 cwd；
- 若两个目录有同名头文件，搜索结果取决于 include 路径顺序，容易埋坑，
  所以工程内头文件名应尽量唯一，或用子目录区分（`#include "net/socket.h"`）。

### 3. 头文件卫士 `#ifndef __X_H__` 的作用

**题目**：说明头文件卫士的原理与作用。

**答案**：头文件卫士利用预处理的条件编译，保证同一翻译单元中**同一个头文件只被展开一次**：

```cpp
#ifndef POINT_H_     // 若 POINT_H_ 未定义
#define POINT_H_     // 立即定义它
class Point {
public:
    Point(double x = 0.0, double y = 0.0);
    double distanceTo(const Point& other) const;
private:
    double x_, y_;
};
#endif               // 结束条件
```

第一次包含时 `__X_H__` 未定义，内容被展开并定义宏；第二次包含时宏已存在，
整个文件体被跳过，从而避免：

- 同一个类/结构体被重复定义（`redefinition of 'class X'`）；
- 同一个 `enum`、`typedef`、模板被重复声明；
- 头文件互相包含（A 包含 B，B 又包含 A）导致的无限递归。

注意事项：

1. 宏名要唯一，通常用**文件路径大写 + 下划线**，如 `PROJECT_NET_SOCKET_H_`。
   以下划线加大写字母开头（如 `__X_H__`）是标准保留标识符，严格来说不应使用，
   但教材和旧代码常用；工程中建议改成 `X_H_` 或 `PROJECT_X_H_`。
2. 头文件卫士只防**同一翻译单元内的重复包含**；不同 `.cpp` 各自包含一次是正常的，
   每个翻译单元都需要看到声明。
3. `#pragma once` 是编译器扩展，语义类似且更简洁，但不是标准；可移植代码用卫士。
4. 卫士不能解决“头文件里定义普通函数/变量”造成的跨翻译单元多重定义，那需要 `inline`
   或把定义移到 `.cpp`。

### 4. `#define MAX 100` 与 `const int MAX = 100` 的区别

**题目**：比较宏常量和 const 常量。

**答案**：

| 对比项 | `#define MAX 100` | `const int MAX = 100;` |
| --- | --- | --- |
| 处理阶段 | 预处理阶段文本替换 | 编译阶段，真正的变量 |
| 类型 | 无类型，替换后由上下文决定 | 明确的 `int` 类型，参与类型检查 |
| 作用域 | 无作用域，从定义点到 `#undef`，无视命名空间/类 | 遵守块/类/命名空间作用域 |
| 能否取地址 | 不能（没有存储实体） | 可以 `&MAX` |
| 调试信息 | 通常看不到符号，调试器只看到字面量 | 调试器可见，符号表有记录 |
| 能否重定义 | 可 `#undef` 后重定义，容易冲突 | 同一作用域不能重定义 |
| 能否作类成员 | 不能；在类内写宏会污染全局 | 可以作静态/非静态成员 |
| 类型安全 | 弱，`MAX` 可被替换进任何上下文 | 强，隐式转换受类型规则约束 |
| 内存 | 不占变量存储（可能产生多个字面量） | 通常放只读数据段，取地址时占存储 |
| 现代替代 | —— | `constexpr int MAX = 100;`（更好） |

示例（`src/02_macro_const`）：

```cpp
#define MAX 100
const int kMax = 100;
namespace demo { const int kMaxDemo = 200; }   // const 有命名空间作用域
std::cout << sizeof(kMax);                     // 4
std::cout << &kMax;                            // 有地址
```

宏的文本替换还会引发意外：`#define SQUARE(x) x * x` 在 `SQUARE(1 + 2)` 处展开为
`1 + 2 * 1 + 2 = 5`，而函数版本得到 9。宏没有类型检查，也不能被调试器按名字查看。

**运行结果**（`src/02_macro_const`）：

```text
宏 MAX = 100
const kMax = 100，sizeof(kMax) = 4
const 变量有地址 &kMax = 0x404000
命名空间内 demo::kMaxDemo = 200
SQUARE(1 + 2) = 5（展开为 1 + 2 * 1 + 2）
函数 square(1 + 2) = 9
#undef 后重新定义 MAX = 999
```

结论：能用 `const` / `constexpr` 就不用宏常量；宏只在条件编译、头文件卫士、
字符串化等预处理场景中不可替代。

## 进阶题（熟练）

### 5. 类函数宏与函数的 4 大区别

**题目**：比较 `#define MAX(a,b) ((a)>(b)?(a):(b))` 这类类函数宏与真正的函数。

**答案**：

1. **展开时机与开销**：宏在预处理阶段做文本替换，没有函数调用开销，但可能造成代码膨胀
   （每次使用都展开一份）；函数在运行期调用，有压栈/跳转开销，但代码只有一份，
   且编译器可以内联优化。
2. **类型检查**：宏没有参数类型，接受任何能拼进表达式的记号，错误往往在展开后才暴露，
   报错信息指向调用处且难以阅读；函数有明确的参数/返回类型，编译器做类型检查、
   隐式转换和重载决议。
3. **求值次数与副作用**：宏参数在宏体中可能出现多次，`MAX(a++, b++)` 会让自增执行两次；
   函数参数在调用前只求值一次，副作用可预测。这是宏最危险的陷阱。
4. **作用域、重载与调试**：宏没有作用域，不能重载，不能取地址，调试器看不到宏名；
   函数遵守作用域，支持重载、默认参数、递归、取地址，符号信息完整。

补充：宏没有返回值概念，宏体最后一个表达式的值被“当作”结果；宏里 `return` 会从调用者
函数返回，语义混乱。C++ 中应优先用 `inline` 函数、函数模板或 `constexpr` 函数替代类函数宏。

### 6. 匿名命名空间为何替代 C 语言的 `static`

**题目**：说明 C++ 推荐用匿名命名空间而非 `static` 做文件私有的原因。

**答案**：C 语言的 `static` 在文件作用域修饰变量/函数时，赋予它们**内部链接**，
使名字只在当前 `.cpp` 可见。C++ 的匿名命名空间做同样的事，但更通用：

1. **适用范围更广**：`static` 只能修饰变量和函数；匿名命名空间可以容纳**类、结构体、
   枚举、模板、类型别名、常量**等所有实体，统一实现“文件私有”。
2. **语义更清晰**：匿名命名空间中的名字具有内部链接，且每个翻译单元拥有**独一无二的**
   命名空间实例，两个文件写同名实体不会冲突；这比 `static` 的“文件作用域”语义更明确。
3. **标准 C++ 风格**：C++ 标准将文件作用域的 `static` 视为兼容 C 的遗留写法，
   推荐匿名命名空间；`static` 在类成员、函数内静态变量上的含义又完全不同，容易混淆。
4. **模板友好**：C 的 `static` 无法修饰模板；匿名命名空间中的模板天然只在本文件可见，
   避免多个 `.cpp` 实例化同名模板时的链接冲突。
5. **避免保留标识符风险**：不需要像 `static` 那样考虑与外部符号重名，链接器不会导出
   这些符号，减少符号表污染。

本作业第 13 次 `homework13/src/03_anon_counter` 已用两个翻译单元验证：
两个 `namespace { int counter; }` 各自独立，链接不冲突。C++ 中若仍写
`static int counter;` 也能达到同样效果，但匿名命名空间是更现代、覆盖面更广的写法。

### 7. `extern` 关键字的两种用法

**题目**：说明 `extern` 的两类语义。

**答案**：

1. **声明外部链接的变量/函数**（引用其他翻译单元的定义）：
   ```cpp
   // a.cpp
   int globalCount = 0;          // 定义，分配存储
   // b.cpp
   extern int globalCount;       // 声明：告诉编译器它定义在别处
   extern void helper();         // 函数声明（函数声明默认就是 extern）
   ```
   `extern` 声明不分配存储，链接时去别的目标文件找定义。
   注意：`extern int x = 1;` 带初始化器时是**定义**，不是声明。
   头文件中通常写 `extern int g;`，在某个 `.cpp` 中写 `int g = 0;`。
2. **指定语言链接（linkage specification）**：`extern "C"` 告诉编译器按 C 的规则
   生成/查找符号（不做 C++ 名字修饰），用于调用 C 库或导出 C 接口：
   ```cpp
   extern "C" {
   #include "c_library.h"
   }
   extern "C" int add(int a, int b);   // 按 C 符号名链接
   ```
   C++ 支持 `extern "C"`、`extern "C++"`，不能嵌套同类链接规范；
   函数指针也可以用 `extern "C"` 声明类型。

一句话：`extern` 修饰对象/函数时表示“定义在别处”；`extern "C"` 表示“按 C 的链接规则”。

### 8. 条件编译 `#ifdef` / `#ifndef` 的使用场景

**题目**：列举条件编译的典型用途。

**答案**：

1. **头文件卫士**：`#ifndef X_H_ / #define X_H_ / #endif`，防止重复包含（见基础题 3）。
2. **平台适配**：同一份代码在 Windows/Linux/macOS 下包含不同头文件、使用不同 API。
   ```cpp
   #ifdef _WIN32
   #include <winsock2.h>
   #elif defined(__linux__)
   #include <sys/socket.h>
   #endif
   ```
3. **调试/发布切换**：`#ifdef DEBUG` 输出日志、开启断言；发布版定义 `NDEBUG` 关闭。
   `assert` 本身就受 `NDEBUG` 控制。
4. **功能开关/版本裁剪**：`#if VERSION >= 2`、`#ifdef ENABLE_SSL` 选择编译哪些模块，
   便于同一代码库做不同配置的产品。
5. **编译器/标准差异**：`#if defined(_MSC_VER)`、`#if __cplusplus >= 201703L`
   处理不同编译器的扩展或语言版本。
6. **测试替身**：`#ifdef UNIT_TEST` 编译 mock 实现，正常构建编译真实实现。
7. **避免重复/昂贵包含**：配合 include guard 减少编译时间。

注意：条件编译在预处理阶段完成，未选中的分支**不参与编译**，因此可以包含当前平台
不存在的头文件；但滥用会让代码难以阅读和测试，能用运行时多态/配置解决的不要全塞给宏。

**运行结果**（`src/03_conditional_compile`，默认 `DEBUG=1`、`VERSION=2`）：

```text
[DEBUG] 调试版本，输出详细日志
[检查] 未定义 NDEBUG，断言/调试代码生效
[版本] 使用 VERSION 2 的新算法
[平台] Windows
  i=1，累计=1
  i=2，累计=3
  i=3，累计=6
  i=4，累计=10
  i=5，累计=15
1..5 之和 = 15
```

说明：若编译时加 `-DNDEBUG -DDEBUG=0` 或修改宏，输出分支会相应变化；
平台分支由编译器预定义宏自动选择。

## 挑战题（拓展）

### 9. 设计一个跨平台 Socket 头文件

**题目**：用 `#ifdef WIN32` / `#ifdef __linux__` 设计跨平台 Socket 头。

**答案**：设计思路是把平台差异收敛到一个头文件中，对上层暴露统一的
`socket_t`、`invalid_socket`、`close_socket()`、`socket_error()`。
Windows 的 socket 类型是 `SOCKET`（无符号指针宽度），无效值是 `INVALID_SOCKET`，
关闭用 `closesocket()`，错误码用 `WSAGetLastError()`；Linux 的 socket 就是 `int`，
无效值 `-1`，关闭用 `close()`，错误码在 `errno`。

`socket_compat.h` 的核心结构：

```cpp
#ifndef SOCKET_COMPAT_H_
#define SOCKET_COMPAT_H_

#if defined(_WIN32) || defined(WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
using socket_t = SOCKET;
const socket_t invalid_socket = INVALID_SOCKET;
inline int close_socket(socket_t s) { return closesocket(s); }
inline int socket_error() { return WSAGetLastError(); }
#elif defined(__linux__) || defined(__unix__)
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
using socket_t = int;
const socket_t invalid_socket = -1;
inline int close_socket(socket_t s) { return ::close(s); }
inline int socket_error() { return errno; }
#else
#error "socket_compat.h: 尚未支持的平台"
#endif
#endif
```

设计要点：

- 用 `defined(_WIN32) || defined(WIN32)` 而不是只判断 `WIN32`：MSVC 默认定义 `WIN32`，
  而 MinGW/GCC 定义 `_WIN32`，两者都判断才稳；
- Linux 同时判断 `__linux__` 与 `__unix__`，兼顾 BSD/macOS 的 POSIX 分支；
- `WIN32_LEAN_AND_MEAN` 必须在 `winsock2.h` 之前定义，避免 `windows.h` 拖入旧版 winsock；
- 关闭函数用 `inline` 放在头文件，避免多个翻译单元重复定义；
- Windows 上真正调用 `socket()` / `closesocket()` 时，链接需要加 `-lws2_32`
  （MSVC 可用 `#pragma comment(lib, "ws2_32.lib")`）；本示例只使用类型和常量，无需链接库；
- 未支持平台用 `#error` 在编译期明确报错，而不是生成不可移植代码。

**运行结果**（`src/04_socket_header`，本机 Windows/MinGW）：

```text
当前平台：Windows（使用 winsock2）
AF_INET = 2，SOCK_STREAM = 1
sizeof(socket_t) = 8 字节
invalid_socket = -1
s == invalid_socket ? 是
close_socket 在本平台映射为 closesocket()
```

说明：Windows 64 位下 `SOCKET` 为 8 字节；`INVALID_SOCKET` 转成有符号整数显示为 -1。
同一份 `main.cpp` 在 Linux 下会走 `#elif __linux__` 分支，`sizeof(socket_t)` 变为 4，
`close_socket` 映射为 `close()`。

### 10. 分析宏 `MAX(a++, b++)` 的执行结果与陷阱

**题目**：分析 `#define MAX(a,b) ((a)>(b)?(a):(b))` 在实参带自增时的行为。

**答案**：宏展开是纯文本替换，`MAX(a++, b++)` 展开为：

```cpp
((a++) > (b++) ? (a++) : (b++))
```

以 `a = 1, b = 2` 为例，执行过程：

1. 计算条件 `(a++) > (b++)`：取 `a` 的旧值 1、`b` 的旧值 2 比较，`1 > 2` 为假；
   同时 `a` 自增为 2，`b` 自增为 3。
2. 条件为假，选择第三个操作数 `(b++)`：取 `b` 的当前值 3 作为结果，`b` 再自增为 4。
3. 结果 `m = 3`，最终 `a = 2`，`b = 4`。

也就是说：`a` 自增 1 次，`b` 自增 2 次。若 `a` 较大，则反过来 `a` 自增 2 次、`b` 1 次。
这违反“每个实参只求值一次”的直觉，程序行为依赖数据大小，极难排查。

陷阱与说明：

- **不能靠加括号解决**：`((a) > (b) ? (a) : (b))` 已经加了括号，仍然重复求值；
  括号只保证优先级，不改变求值次数。
- **未定义行为风险**：`MAX(a++, b++)` 中两个自增作用于不同对象，且条件运算符第一个
  操作数之后有序列点，因此本例是良定义的；但若写成 `MAX(a++, a++)`，同一对象在
  无序列点之间被修改两次，属于未定义行为（UB）。
- **混合类型**：宏不进行类型检查，`MAX(2.5, 3.5)` 直接按 double 比较，看似方便，
  但如果两个参数类型不同（`int` 与 `unsigned`），比较规则可能出乎意料。
- **多次求值的其他表现**：`MAX(f(), g())` 可能调用函数两次；`MAX(x, y)` 中若参数是
  `i++`、`--n`、赋值表达式，都会出现类似问题。

正确替代：

```cpp
template <typename T>
constexpr const T& maxRef(const T& a, const T& b) { return a > b ? a : b; }
// 或 std::max，注意 std::max(a++, b++) 同样只求值一次（传值/引用绑定各一次）
```

函数/模板的参数在调用前只求值一次，且有类型检查，是安全写法。

**运行结果**（`src/05_macro_side_effect`）：

```text
宏版本 MAX(a++, b++):  m=3，a=2，b=4
函数版本 safeMax(a++, b++): n=2，a=2，b=3
宏也接受 double: MAX(2.5, 3.5) = 3.5
MAX(i++, 1) = 3，i=4，array[0]=10
```

说明：宏版本 `b` 自增了两次（2→3→4）；函数版本两个参数各只自增一次；
`MAX(i++, 1)` 在 `i=2` 时条件为真，`i` 从 2 增到 4，结果取到 3。

### 11. `constexpr`（C++11）为何是宏常量的最佳替代？

**题目**：论述 `constexpr` 相对宏常量的优势。

**答案**：`constexpr` 表示“可以在编译期求值的常量表达式”，它兼具宏的编译期能力和
const 的类型安全：

1. **有类型、参与类型检查**：`constexpr int MAX = 100;` 是真正的 `int` 常量，
   编译器检查类型、隐式转换、溢出；宏只是文本，`#define MAX 100` 没有类型。
2. **有作用域**：可以放在命名空间、类、函数内，遵守 C++ 名字查找规则；
   宏从定义点到 `#undef` 全局生效，容易污染。
3. **可用于编译期上下文**：数组长度、模板实参、`static_assert`、枚举初值、
   `case` 标签都要求常量表达式，`constexpr` 变量/函数可直接使用：
   ```cpp
   constexpr int square(int x) { return x * x; }
   int table[square(3)];                       // 长度 9
   static_assert(square(5) == 25, "compile-time");
   std::array<int, square(4)> a;               // 模板实参
   ```
4. **可用于运行期**：同一个 `constexpr` 函数，实参是编译期常量时在编译期求值，
   否则退化为普通函数在运行期调用；宏无法做到“一份代码两种时机”。
5. **可调试、可重载、可递归**：`constexpr` 函数有函数签名、符号信息，支持重载、
   模板、递归（如 `factorial`）；宏不能重载、不能递归、调试器看不到。
6. **无文本替换副作用**：`constexpr` 函数参数只求值一次，不会出现 `MAX(a++, b++)`
   这类重复求值；也没有优先级/括号陷阱。
7. **C++ 标准的演进**：
   - C++11：`constexpr` 函数体基本只能有一条 `return`，变量可作常量表达式；
   - C++14：放宽为局部变量、循环、多语句；
   - C++17：`inline constexpr` 变量可在头文件定义，`if constexpr` 编译期分支；
   - C++20：`consteval` 强制编译期求值、`constinit` 强制静态初始化、
     `std::is_constant_evaluated()` 区分求值时机。
   
   本机 GCC 8.1 只支持到 C++17，`consteval` 等 C++20 特性无法编译；
   下面的标准写法仅作说明，本作业用 C++17 的 `constexpr` 完成等价验证：
   ```cpp
   // C++20 标准写法（本机 GCC 8.1 不支持，未参与编译）
   consteval int square(int x) { return x * x; }
   // int y = square(runtime);   // 错误：consteval 函数必须编译期求值
   ```
8. **替代宏的边界**：`constexpr` 不能替代条件编译（`#ifdef`）、头文件卫士、
   字符串化（`#`）、记号粘贴（`##`）等预处理功能；这些场景仍需宏。
   但对“常量”和“小型计算函数”，`constexpr` 是首选。

**运行结果**（`src/06_constexpr`，GCC 8.1 / C++17）：

```text
constexpr MAX = 100
constexpr PI = 3.14159
square(3) = 9，table 元素个数 = 9
square(4) = 16，std::array 大小 = 16
factorial(5) = 120
factorial(10) = 3628800
运行期参数 square(7) = 49（constexpr 函数也可在运行期调用）
```

说明：`static_assert(square(5) == 25)` 与 `static_assert(factorial(5) == 120)`
在编译期通过，证明函数被常量求值；同一 `square` 接收运行期变量 `runtime` 时也能调用，
体现“编译期/运行期两用”。相比 `#define`，它没有类型漏洞和重复求值问题。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_three_files` | 基础 1 | `point.h` + `point.cpp` + `main.cpp` 三件套 |
| `src/02_macro_const` | 基础 4 | 宏常量与 const 常量的类型、作用域、地址、替换对比 |
| `src/03_conditional_compile` | 进阶 8 | `#ifdef` / `#ifndef` / `#if defined` 的调试、版本、平台分支 |
| `src/04_socket_header` | 挑战 9 | 跨平台 `socket_compat.h`，Windows/Linux 条件编译 |
| `src/05_macro_side_effect` | 挑战 10 | `MAX(a++, b++)` 重复求值陷阱与函数替代 |
| `src/06_constexpr` | 挑战 11 | `constexpr` 常量/函数、`static_assert`、编译期数组 |

编译与运行（每个目录）：

```bash
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

# 第 13 次课后作业：命名空间与枚举

> 题目见 [题目.png](题目.png)。

本次作业围绕作用域、命名空间和枚举展开：基础题梳理概念，进阶题用 `myown::geometry`、
匿名命名空间计数器和 `enum class` 做上机验证，挑战题分析操作系统内核的命名空间隔离
以及头文件中 `using namespace` 的危害。

## 基础题（必会）

### 1. 写出 C++ 的 5 种作用域名称，并各举一个例子

**题目**：列出 C++ 中常见的五种作用域，并分别给出例子。

**答案**：C++ 标准中的作用域种类比五种更多（还有枚举作用域、模板形参作用域等），
课程中通常重点掌握下面五种：

| 作用域 | 名字可见范围 | 例子 |
| --- | --- | --- |
| 块作用域（局部作用域） | 从声明点到所在 `{}` 结束 | 函数体内、`if`/`for` 语句块内定义的变量 |
| 文件作用域（全局作用域） | 从声明点到文件末尾，可被其他翻译单元 `extern` 引用 | 在所有函数外定义的 `int globalValue = 100;` |
| 命名空间作用域 | 命名空间内部，外部需用 `ns::` 或 `using` 访问 | `namespace demo { int value; }` 中的 `value` |
| 类作用域 | 类体内，访问需经对象、类名或 `this` | 类的成员变量、成员函数、静态成员 |
| 函数作用域 | 整个函数体，最典型的是 `goto` 标签 | 函数内的 `label:` 标签在函数任意位置可见 |

另外还有**函数原型作用域**：函数声明中形参的名字只在那个声明内有效，
例如 `void f(int x);` 里的 `x`，定义时可以写成 `void f(int) {}`。它和函数作用域不是一回事。

例子（完整演示见 `src/01_scope_demo`）：

```cpp
int globalValue = 100;                 // 文件作用域
namespace demo { int globalValue = 200; }   // 命名空间作用域
struct Box {
    static int count;                  // 类作用域（静态成员）
    int value;                         // 类作用域（非静态成员）
};
void prototype(int x);                 // 函数原型作用域：x 只在本声明内可见
int main() {
    int globalValue = 300;             // 块作用域，遮蔽全局同名变量
    for (int i = 0; i < 3; ++i) { }    // i 属于 for 语句的块/语句作用域
    goto end;                          // 标签具有函数作用域
end:
    return 0;
}
```

**运行结果**（`src/01_scope_demo`）：

```text
全局变量 ::globalValue = 100
命名空间 demo::globalValue = 200
类静态成员 Box::count = 7
main 块中的 globalValue = 300
被遮蔽后仍可用 :: 访问全局值 = 100
内层块中的 globalValue = 400
for 语句作用域 i = 0
for 语句作用域 i = 1
for 语句作用域 i = 2
goto 跳转后 jumps = 0（函数作用域标签）
对象 b 的成员 value = 42
```

说明：块作用域可以嵌套并遮蔽外层同名变量；被遮蔽的全局变量仍可用 `::globalValue`
访问；`goto` 能跳到函数后面的标签，正是标签具有函数作用域的体现。

### 2. 命名空间使用的 3 种方式分别是什么？

**题目**：说明使用命名空间成员的三种方式。

**答案**：

1. **作用域解析运算符完全限定**：`ns::name`。最明确，不引入任何额外名字，
   适合头文件和大型工程。
   ```cpp
   std::cout << myown::geometry::area(2.0) << '\n';
   ```
2. **using 声明**：`using ns::name;`。只把某一个名字引入当前作用域，
   之后可直接写 `name`。粒度小、风险低，是 .cpp 文件中的常用做法。
   ```cpp
   using myown::geometry::volume;
   double v = volume(2.0, 5.0);
   ```
3. **using 指令**：`using namespace ns;`。把整个命名空间的所有名字“摊开”到当前作用域，
   写起来最省事，但最容易造成重名冲突，只建议在函数内部或 .cpp 的局部范围使用。
   ```cpp
   {
       using namespace myown::geometry;
       double a = area(1.0);
   }
   ```
   另外还有**命名空间别名** `namespace geo = myown::geometry;`，它只是给命名空间起短名，
   本身不算“使用成员”的方式，但常和以上三种配合使用。

三种方式的取舍：完全限定 > using 声明 > using 指令；作用域越大越应偏向左边。
头文件中只应使用完全限定写法。

### 3. `::` 在什么场景下使用？

**题目**：说明作用域解析运算符 `::` 的典型使用场景。

**答案**：

1. **访问被遮蔽的全局名字**：局部变量与全局变量同名时，`::x` 强制访问全局的 `x`。
   ```cpp
   int x = 1;
   void f() { int x = 2; std::cout << ::x; }   // 输出 1
   ```
2. **访问命名空间成员**：`std::cout`、`myown::geometry::area`，左侧是命名空间名。
3. **在类外定义成员函数或静态数据成员**：`void Point::move(int dx)`、
   `int Box::count = 0;`，左侧是类名，表示该名字属于类作用域。
4. **访问类的静态成员或嵌套类型**：`Box::count`、`Outer::Inner`。
5. **访问未限定枚举的枚举值**：`Color::RED`（C++11 起未限定枚举也允许这样写）。
6. **强制调用全局版本的函数/运算符**：例如在重载了 `operator new` 的类中，
   `::new` 表示全局 `operator new`；`::open` 表示全局 `open` 而不是成员函数。
7. **左侧为空表示全局命名空间**：`::main` 不合法，但 `::printf`、`::globalValue` 合法。
   匿名命名空间中的名字不能这样访问，因为它们本来就没有对外名字。

完整示例可参考 `src/01_scope_demo` 中的 `::globalValue` 与 `Box::count`。

### 4. 匿名命名空间的核心作用是什么？

**题目**：说明匿名命名空间（unnamed namespace）的作用。

**答案**：匿名命名空间的核心作用是**给其中的名字内部链接（internal linkage），
使它们只在当前翻译单元（.cpp 文件）内可见**，相当于“文件私有”。

要点：

- 每个 .cpp 文件中的匿名命名空间都是**互不相同的命名空间**，即使两个文件写了同名变量，
  链接时也不会冲突；它们各自有独立实体。
- 在同一个文件内可以直接用不加限定的名字访问，不需要 `ns::`。
- 它是 C++ 中替代 C 语言 `static` 的推荐写法：`static` 只能修饰变量和函数，
  而匿名命名空间还能容纳**类型、模板、常量**等所有名字。
- 常用于：文件内部的辅助函数、私有的全局计数器、单例对象、实现细节，
  避免污染全局符号表、避免不同 .cpp 之间重定义。
- 注意：匿名命名空间是**编译期/链接期的名字可见性控制**，不是运行期的安全隔离。

上机验证见进阶题 6。

## 进阶题（熟练）

### 5. 设计一个 `myown::geometry` 命名空间，包含 `area` / `volume` 函数

**题目**：设计命名空间 `myown::geometry`，提供面积和体积计算函数。

**答案**：把几何常量 `PI` 和四个重载函数放进 `myown::geometry`：
`area(double r)` 求圆面积，`area(double w, double h)` 求矩形面积，
`volume(double r, double h)` 求圆柱体积，`volume(double l, double w, double h)` 求长方体体积。
函数重载依靠参数个数/类型区分，调用时再分别演示完全限定、using 声明、命名空间别名三种方式。

```cpp
namespace myown {
namespace geometry {
constexpr double PI = 3.14159265358979323846;
double area(double radius) { return PI * radius * radius; }
double area(double width, double height) { return width * height; }
double volume(double radius, double height) { return PI * radius * radius * height; }
double volume(double length, double width, double height) {
    return length * width * height;
}
} // namespace geometry
} // namespace myown
```

`main` 中的三种访问方式：

```cpp
std::cout << myown::geometry::area(2.0);          // 完全限定
using myown::geometry::volume;                    // using 声明
std::cout << volume(2.0, 5.0);
namespace geo = myown::geometry;                  // 命名空间别名
{ using namespace geo; std::cout << area(1.0); }  // using 指令（局部）
```

**运行结果**（`src/02_myown_geometry`）：

```text
圆 r=2 面积: 12.5664
矩形 3x4 面积: 12.0000
圆柱 r=2,h=5 体积: 62.8319
长方体 2x3x4 体积: 24.0000
别名 geo 下圆 r=1 面积: 3.1416
PI = 3.1416
```

说明：`area(2.0)` 与 `area(3.0, 4.0)` 按参数个数正确重载；输出保留 4 位小数。
`PI` 使用 `constexpr`，在编译期即可确定，比宏更安全。

### 6. 用匿名命名空间实现“文件内私有计数器”

**题目**：借助匿名命名空间，让计数器只在当前文件内可见。

**答案**：把计数器放进匿名命名空间，并提供对外的 `bump/get` 接口。
为了证明“每个文件各有一份”，建立两个翻译单元 `counter_a.cpp` 和 `counter_b.cpp`，
两者都定义 `namespace { int counter; }`，初值分别为 0 和 100；`main.cpp` 只声明并调用
外部接口，不接触 `counter` 本身。

`counter_a.cpp`：

```cpp
namespace {
int counter = 0;          // 内部链接，只属于本翻译单元
}
void bumpA() { ++counter; }
int getA() { return counter; }
const int* addressA() { return &counter; }
```

`counter_b.cpp` 结构相同，只是初值为 100、函数名换成 `B`：

```cpp
namespace {
int counter = 100;
}
void bumpB() { ++counter; }
int getB() { return counter; }
const int* addressB() { return &counter; }
```

`main.cpp`：

```cpp
int main() {
    bumpA(); bumpA(); bumpA();
    bumpB();
    std::cout << "文件 A 的计数器 = " << getA() << '\n';
    std::cout << "文件 B 的计数器 = " << getB() << '\n';
    std::cout << "A 的 counter 地址 = " << addressA() << '\n';
    std::cout << "B 的 counter 地址 = " << addressB() << '\n';
}
```

**运行结果**（`src/03_anon_counter`，三个 .cpp 一起编译）：

```text
文件 A 的计数器 = 3
文件 B 的计数器 = 101
A 的 counter 地址 = 0x407030
B 的 counter 地址 = 0x403010
两份 counter 地址不同，说明各自是独立的文件内私有变量
```

说明：两个 `counter` 同名却可以同时链接，因为匿名命名空间使它们具有内部链接；
如果去掉匿名命名空间，链接器会报 `multiple definition of 'counter'`。
`addressA/addressB` 返回的地址不同，进一步说明它们是两个独立对象。
这正是 C 语言 `static int counter;` 的 C++ 等价写法，而且匿名命名空间还能保护类型名。

### 7. 比较 `enum` 与 `enum class` 的差异，并写出 `enum class` 的访问语法

**题目**：对比两种枚举，说明 `enum class` 如何访问。

**答案**：

| 对比项 | `enum`（未限定作用域） | `enum class`（限定作用域，C++11） |
| --- | --- | --- |
| 枚举值作用域 | 泄漏到外层作用域，直接写 `RED` | 限定在枚举内，必须写 `Color::RED` |
| 隐式转整数 | 可以隐式转换为 `int` | 不允许，必须 `static_cast<int>` |
| 与整数比较 | 可直接比较 | 需显式转换 |
| 不同枚举同名值 | 同一作用域内会冲突 | 允许，如 `Color::RED` 与 `Light::RED` 共存 |
| 底层类型 | 由编译器选择，通常 `int` | 可指定，如 `enum class Status : unsigned char` |
| 前置声明 | C++11 前不能前置声明（无固定底层类型） | 可以前置声明（底层类型确定） |
| 类型安全 | 弱，容易和整数混用 | 强，减少误用 |

`enum class` 的访问语法：

```cpp
enum class Direction { North, South, East, West };
Direction d = Direction::East;              // 定义/赋值
int x = static_cast<int>(Direction::East);  // 显式转整数
switch (d) {
case Direction::North: return "North";      // case 中也要写全限定名
case Direction::South: return "South";
case Direction::East:  return "East";
case Direction::West:  return "West";
}
```

**运行结果**（`src/04_enum_class`）：

```text
enum Color GREEN = 1，隐式转 int = 1
enum class Direction::East -> East
static_cast<int>(Direction::East) = 2
Status::Error = 1，底层类型大小 = 1 字节
Light::RED = 0，Color 的 RED = 0，两者互不干扰
```

说明：`Color` 的 `GREEN` 可直接当整数用；`Direction::East` 不能隐式转 `int`，
代码中必须 `static_cast`；`Status` 指定 `unsigned char` 后大小只有 1 字节；
`Light::RED` 与 `Color::RED` 同名但不冲突，体现了 `enum class` 的作用域隔离。

## 挑战题（拓展）

### 8. 分析：珞珈操作系统内核为何必须用 namespace 隔离 driver / fs / net 子系统？

**题目**：结合操作系统内核结构，分析命名空间隔离子系统的必要性。

**答案**：操作系统内核由驱动（driver）、文件系统（fs）、网络协议栈（net）等多个子系统组成，
每个子系统都可能有 `init`、`open`、`read`、`write`、`buffer`、`lock` 这类通用名字。
如果全部堆在全局命名空间，会产生四类问题：

1. **符号冲突与链接错误**：两个子系统都定义全局 `init()` 或 `struct buffer`，链接时会
   `multiple definition`，或者更隐蔽地“链接到错误的那个实现”。C++ 的 ODR（单一定义规则）
   要求全局实体全程序唯一，命名空间把同名实体变成 `driver::init`、`net::init`，
   从根本上消除冲突。
2. **依赖关系不清晰**：`driver::init()` 一眼看出归属，代码审查和分层设计更容易；
   反之，全局的 `init()` 让调用者无法判断自己依赖的是哪一层，容易形成隐式耦合。
   内核强调分层（driver 依赖 HAL，fs 依赖 block 层，net 依赖 driver），
   命名空间把这种架构意图写进代码。
3. **可演化性与可裁剪性**：嵌入式内核常按配置裁剪子系统。若名字全局唯一，
   增删一个驱动可能影响无关模块；限定在 `driver::` 内后，子系统可以独立替换、
   甚至可以给不同版本使用 inline namespace 做 ABI 版本管理。
4. **测试与模拟**：单元测试可以用 `test::driver::init` 或命名空间别名替换真实实现，
   不会与内核符号打架；也便于在同一进程里同时链接真实实现和 mock。

需要强调：C++ 的 namespace 只是**编译期名字管理**，并不提供运行期的地址空间隔离或权限隔离；
内核真正的隔离靠页表、特权级、 capability 等机制。命名空间解决的是“符号级”的模块化，
是大型 C++ 内核工程（如 Fuchsia、Windows 内核的 C++ 部分）组织 driver/fs/net 的第一道防线。
珞珈 OS 作为教学内核，子系统多、迭代快，助教和学生并行开发，命名空间能显著降低合并冲突与误链接。

### 9. 反例：为何严禁在头文件中写 `using namespace xxx;`？

**题目**：解释头文件中禁止 `using namespace` 的原因。

**答案**：头文件会被 `#include` **文本展开**到每一个包含它的翻译单元中，因此头文件里的
`using namespace xxx;` 相当于强行给所有包含者“全局摊开”该命名空间，后果包括：

1. **污染所有包含者**：包含者可能根本不想引入 `xxx`，却被塞进成百上千个名字，
   这叫“命名空间污染”。包含得越多，全局名字越拥挤。
2. **名字冲突与二义性**：如果另一个头文件也 `using namespace yyy;`，两个命名空间里有同名
   `sort`/`count`/`error`，调用处就会出现 `ambiguous` 编译错误；更糟的是，原本能编译的代码
   在新增一个 `#include` 后突然失败，且错误信息指向调用点而非真正的元凶。
3. **包含顺序敏感**：`using` 指令的效果与出现位置有关，头文件顺序一变，名字查找结果就变，
   产生“换个 include 顺序就编译不过”的脆弱工程。
4. **破坏 ADL 与重载决议**：候选函数集合被意外扩大，可能选中错误的重载，
   甚至改变模板实例化结果。
5. **违背“头文件应自包含且最小影响”原则**：头文件应只声明接口，把实现细节和便捷写法
   留在 .cpp 中。

正确做法：

- 头文件中一律写完全限定名：`std::string`、`myown::geometry::area`。
- 在 .cpp 文件顶部或函数内部使用 `using` 声明/指令，影响范围可控。
- 命名空间别名 `namespace fs = std::filesystem;` 也应尽量放在 .cpp 中；
  若必须出现在头文件，至少限定在类/函数作用域内。
- 例外：`using namespace std::string_literals;` 这种 literals 命名空间若只在函数内使用，
  影响很小，但仍不建议放在头文件全局位置。

一句话：头文件是“公共契约”，任何 `using namespace` 都会把私有偏好强加给所有用户，
所以必须禁止。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_scope_demo` | 基础题 1 | 演示五种作用域、变量遮蔽、`::` 和 `goto` 标签 |
| `src/02_myown_geometry` | 进阶题 5 | `myown::geometry` 命名空间与 area/volume 重载，三种访问方式 |
| `src/03_anon_counter` | 进阶题 6 | 两个翻译单元各用匿名命名空间保存私有计数器 |
| `src/04_enum_class` | 进阶题 7 | `enum` 与 `enum class` 的转换、作用域、底层类型对比 |

编译与运行（每个目录）：

```bash
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

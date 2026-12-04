# 第 19 次课后作业：动态内存管理

> 题目见 [题目.png](题目.png)。

本次作业围绕 `new`/`delete`、`new[]`/`delete[]`、深浅拷贝、`unique_ptr`、`shared_ptr`/`weak_ptr`
以及断言展开。所有可运行程序均用 `g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK` 编译并实际运行。

## 基础题（必做）

### 1. 写出运行时读入 n 并创建 n 个 double 的完整语句（含释放）

**题目**：写出运行时读入 `n` 并创建 `n` 个 `double` 的完整语句，包含释放。

**答案**：

```cpp
#include <iostream>

int main() {
    int n = 0;
    std::cin >> n;                    // 运行时确定大小
    double* a = new double[n];        // 动态分配 n 个 double
    // 若需要零初始化，写成 new double[n]()；这里随后会逐个读入
    for (int i = 0; i < n; ++i)
        std::cin >> a[i];

    // ... 使用 a[0] ~ a[n-1] ...

    delete[] a;                       // 必须与 new[] 配对
    a = nullptr;                      // 防止悬空指针
    return 0;
}
```

要点：

1. `new double[n]` 在堆上分配 `n * sizeof(double)` 字节，返回首元素地址；
2. `n` 可以是运行期变量，这是动态数组相对普通数组的核心优势；
3. `new[]` 必须用 `delete[]` 释放，不能只写 `delete`；
4. 释放后把指针置空，避免误用悬空指针（对同一指针重复 `delete[]` 也是未定义行为，置空后 `delete[] nullptr` 是安全的）；
5. `new` 失败会抛出 `std::bad_alloc`；实际工程更推荐 `std::vector<double>` 或 `std::unique_ptr<double[]>`，由 RAII 自动释放。

**运行命令与结果**（`src/01_new_double_array`，输入 `n=5` 和 5 个数）：

```text
$ printf '5\n1.5 2.5 3.5 4.5 5.5\n' | ./app.exe
请输入元素个数 n：请输入 5 个 double：元素为：1.5 2.5 3.5 4.5 5.5
和 = 17.5，平均值 = 3.5
已执行 delete[] a 并将 a 置为 nullptr
```

### 2. new Point[10] 和 delete ptr（无 []）混用会怎样？

**题目**：`new Point[10]` 与 `delete ptr`（不带 `[]`）混用会发生什么？

**答案**：这是**未定义行为**，标准不保证任何确定结果。常见表现是程序崩溃、堆损坏或只析构部分对象。

原因：

1. `new Point[10]` 除了分配 10 个对象的内存，通常还保存一个“数组cookie”记录元素个数；`delete[]`
   需要读取这个信息，才能对 10 个元素逐个调用析构并正确释放整块内存；
2. `delete ptr` 是标量删除，编译器按“单个对象”处理：通常只对 `ptr[0]` 调用一次析构（也可能一次都不调用，
   取决于实现），并且可能用错误的地址/方式释放内存；
3. 其余 9 个对象的析构函数不会执行，若它们持有资源（文件、堆内存）就会泄漏；
4. 释放方式不匹配还可能破坏堆管理器的内部结构，导致之后任意时刻崩溃，问题难以定位。

反向混用（`new Point` 配 `delete[]`）同样是未定义行为。

正确配对：

```cpp
Point* p = new Point[10];
delete[] p;          // 数组 new[] 必须配 delete[]

Point* q = new Point;
delete q;            // 单个对象 new 配 delete
```

编译器通常不会对 `new[]`/`delete` 混用报错，`-Wall -Wextra` 也未必能发现，因此更应依赖
`std::vector<Point>` 或 `std::unique_ptr<Point[]>` 从根源上避免手写配对。本题是概念分析，不单独写程序，
以免故意触发未定义行为。

### 3. int (*cp)[9][8] = new int[7][9][8]; 中 cp 的类型含义？

**题目**：`int (*cp)[9][8] = new int[7][9][8];` 中 `cp` 的类型是什么含义？

**答案**：`cp` 的类型是 **“指向 `int[9][8]` 的指针”**，即 `int (*)[9][8]`。

```text
int (*cp)[9][8]
     │   └──┬──┘
     │      └── 指向的数组类型：9 行 × 8 列的 int 二维数组
     └───────── cp 是一个指针
```

`new int[7][9][8]` 分配的是 7 个“9×8 的 int 平面”，返回指向第一个平面的指针，类型正好是
`int (*)[9][8]`，所以可以直接初始化 `cp`。

```cpp
cp[i]            // 第 i 个平面，类型 int[9][8]
cp[i][j]         // 第 i 个平面的第 j 行，类型 int[8]
cp[i][j][k]      // 一个 int 元素
(*cp)[j][k]      // 第一个平面的元素，等价于 cp[0][j][k]

delete[] cp;     // 释放整个三维数组
```

指针算术：`cp + 1` 前进一个平面，即 `9*8*sizeof(int) = 288` 字节（`int` 为 4 字节时）。
注意只有第一维 `7` 是动态的，后两维 `9`、`8` 必须是编译期常量，因为它们决定元素类型的大小。
如果写成 `int* p = new int[7*9*8]`，则是把三维数组拍平成一维，访问需自己算下标 `p[(i*9+j)*8+k]`。

## 进阶题（熟练）

### 4. 完善 ArrayOfPoints：添加复制构造函数防止浅拷贝双释放

**题目**：完善 `ArrayOfPoints`，添加复制构造函数，防止浅拷贝导致的双重释放。

**答案**：`ArrayOfPoints` 内部持有 `Point* points_`，析构函数执行 `delete[] points_`。若使用编译器默认的
拷贝构造函数，新对象只是复制指针值，两个对象指向同一块堆内存；两者析构时会对同一块内存 `delete[]` 两次，
即“双重释放”，属于未定义行为，通常直接崩溃。

解决方法是**深拷贝**：为新对象重新分配一块同样大小的数组，再把每个元素复制过去。由于同时拥有析构函数、
拷贝构造和拷贝赋值，遵循“三法则”（Rule of Three）一并实现拷贝赋值：

```cpp
ArrayOfPoints::ArrayOfPoints(const ArrayOfPoints& other)
    : points_(new Point[other.size_]), size_(other.size_) {
    for (int i = 0; i < size_; ++i)
        points_[i] = other.points_[i];   // 复制元素的值
}

ArrayOfPoints& ArrayOfPoints::operator=(const ArrayOfPoints& other) {
    if (this != &other) {
        Point* newPoints = new Point[other.size_];   // 先分配并拷贝
        for (int i = 0; i < other.size_; ++i)
            newPoints[i] = other.points_[i];
        delete[] points_;                            // 成功后再释放旧内存
        points_ = newPoints;
        size_ = other.size_;
    }
    return *this;
}
```

拷贝构造中先 `new Point[n]` 默认构造 n 个元素，再用 `Point` 的拷贝赋值写入值；这仍然是深拷贝，
两个 `ArrayOfPoints` 不共享任何 `Point` 对象。`Point` 自身也定义了拷贝构造/析构，用于统计存活对象数。

**运行结果**（`src/04_array_of_points_copy`）：

```text
=== 创建 a(3) ===
a = (1,10) (2,20) (3,30) 
=== 拷贝构造 b(a)，深拷贝 3 个 Point ===
修改 b[0].x = 100 后：
  a[0] = (1,10)（不受影响，说明是深拷贝）
  b[0] = (100,10)
=== 拷贝赋值 c = b ===
  析构 Point(0,0)，存活 9
  c.size() = 3，c[0] = (100,10)
=== 离开作用域，a、b、c 依次析构 ===
  析构 Point(3,30)，存活 8
  析构 Point(2,20)，存活 7
  析构 Point(100,10)，存活 6
  析构 Point(3,30)，存活 5
  析构 Point(2,20)，存活 4
  析构 Point(100,10)，存活 3
  析构 Point(3,30)，存活 2
  析构 Point(2,20)，存活 1
  析构 Point(1,10)，存活 0
```

修改 `b[0]` 不影响 `a[0]`，且三个对象析构后存活对象数为 0，说明每块内存只被释放一次，没有双释放。

### 5. 把例 6-17 改用 unique_ptr<Point[]> 重写

**题目**：把例 6-17 的动态对象数组改用 `unique_ptr<Point[]>` 重写。

**答案**：`std::unique_ptr<T[]>` 是数组特化版本，析构时自动调用 `delete[]`，无需手写释放；
它独占所有权，禁止拷贝，只能移动，从类型上杜绝浅拷贝和双释放。

```cpp
#include <memory>

std::unique_ptr<Point[]> pts(new Point[3]);
pts[0].x = 1;  pts[0].y = 2;
// ...
// 离开作用域时自动 delete[]，不必写 delete[]
```

也可用 `std::make_unique<Point[]>(3)`（C++14 起支持，本机 GCC 8.1 可用）。
`pts[i]` 返回元素引用；`pts.get()` 取原始指针；需要转移所有权时用 `std::move(pts)`。
不能写 `std::unique_ptr<Point[]> q = pts;`，拷贝构造已被删除。

**运行结果**（`src/05_unique_ptr_array`）：

```text
=== unique_ptr<Point[]> 管理动态对象数组 ===
元素：(1,2) (3,4) (5,6) 
离开作用域，unique_ptr 自动对数组执行 delete[]
  析构 Point(5,6)
  析构 Point(3,4)
  析构 Point(1,2)
无需手写 delete[]，也没有浅拷贝/双释放风险
```

### 6. 解释 assert 只在调试期生效的原因（NDEBUG 宏）

**题目**：解释 `assert` 只在调试期生效的原因（`NDEBUG` 宏）。

**答案**：`assert` 不是函数，而是 `<cassert>` 中定义的宏。它的行为由 `NDEBUG` 宏控制：

```cpp
// <cassert> 内部大致逻辑
#ifdef NDEBUG
#define assert(expr) ((void)0)          // 被替换为空语句
#else
#define assert(expr) /* 检查 expr，失败则打印并 abort */
#endif
```

因此：

1. 默认（未定义 `NDEBUG`）时，`assert(expr)` 会在运行时求值 `expr`，为假则输出表达式、文件名、行号并调用 `abort()`；
2. 编译时定义 `NDEBUG`（如 `g++ -DNDEBUG`，Release 构建通常默认定义），所有 `assert` 在预处理阶段就被替换成
   `((void)0)`，不生成任何运行时代码，也不求值表达式；
3. 所以 `assert` 适合检查“程序内部不变量、不可能发生的情况”，不适合校验用户输入或必须始终执行的逻辑；
4. 由于 `NDEBUG` 下表达式会被整体删除，**不要把有副作用的操作写进 assert**，例如
   `assert(++i < n)`，调试版会自增，发布版不会，导致行为不一致；
5. `assert` 的失败不是异常，不能被 `catch` 捕获；需要可恢复的错误处理时应使用异常或返回错误码；
6. `static_assert` 是编译期断言，不受 `NDEBUG` 影响。

本程序分别用普通方式和 `-DNDEBUG` 编译。注意定义 `NDEBUG` 后，`assert(x > 0)` 被移除，变量 `x`
只被定义而未被使用，GCC 会给出 `-Wunused-variable` 警告——这正说明断言中的代码在发布版中确实消失了。

**运行结果**（`src/06_assert_ndebug`）：

普通编译（`g++ -std=c++17 -Wall -Wextra ...`）：

```text
本次编译未定义 NDEBUG：assert 生效
10 / 2 = 5
assert(x > 0) 通过，程序继续执行
```

加 `-DNDEBUG` 编译：

```text
本次编译定义了 NDEBUG：assert 已被预处理移除
10 / 2 = 5
assert(x > 0) 通过，程序继续执行
```

（`-DNDEBUG` 编译时 GCC 会额外提示 `warning: unused variable 'x'`，原因如上。）

## 挑战题（拓展）

### 7. 实现二维动态数组的封装类（构造 new[]、析构逐行 delete[]）

**题目**：实现二维动态数组的封装类，构造时 `new[]`，析构时逐行 `delete[]`。

**答案**：用“指针的指针”`int** data_` 表示行数组：先分配 `rows` 个 `int*`，再为每行分配 `cols` 个 `int`。
析构顺序与构造相反：先逐行 `delete[] data_[i]`，再 `delete[] data_`。

```cpp
Matrix(int rows, int cols)
    : data_(new int*[rows]), rows_(rows), cols_(cols) {
    for (int i = 0; i < rows_; ++i)
        data_[i] = new int[cols_]();   // 每行零初始化
}

~Matrix() {
    for (int i = 0; i < rows_; ++i)
        delete[] data_[i];             // 先释放每一行
    delete[] data_;                    // 再释放行指针数组
}
```

因为类管理裸资源，还必须实现深拷贝构造与拷贝赋值（三法则）。本程序用“拷贝构造 + swap”实现赋值，
先构造临时副本，成功后再交换，保证异常安全：

```cpp
Matrix& operator=(const Matrix& other) {
    if (this != &other) {
        Matrix tmp(other);
        swap(tmp);
    }
    return *this;
}
```

注意：构造函数中若某一行 `new` 抛出 `bad_alloc`，已分配的行会泄漏；严格的生产代码应加 try/catch 清理，
或直接用 `std::vector<std::vector<int>>`。这里为演示 `new[]`/`delete[]` 而保留裸指针，并在 README 中说明该局限。

**运行结果**（`src/07_dynamic_2d_array`）：

```text
原矩阵 m(3x4)：
0 1 2 3
10 11 12 13
20 21 22 23
深拷贝并修改 copy(0,0)=999：
999 1 2 3
10 11 12 13
20 21 22 23
原矩阵 m 不受影响：
0 1 2 3
10 11 12 13
20 21 22 23
拷贝赋值后的 assigned：
0 1 2 3
10 11 12 13
20 21 22 23
```

### 8. 分析 shared_ptr 循环引用为何泄漏，weak_ptr 如何破局

**题目**：分析 `shared_ptr` 循环引用为何导致泄漏，`weak_ptr` 如何打破循环。

**答案**：`shared_ptr` 用引用计数管理对象：每多一个 `shared_ptr` 指向对象，强引用计数加 1；计数归零时
才销毁对象。若两个对象互相持有对方的 `shared_ptr`：

```cpp
struct Node {
    std::shared_ptr<Node> next;
};

auto a = std::make_shared<Node>("A");
auto b = std::make_shared<Node>("B");
a->next = b;      // B 的强计数 +1
b->next = a;      // A 的强计数 +1
```

离开作用域后，外部的 `a`、`b` 释放，A、B 的强计数各减 1，但仍然各为 1（对方还持有），永远到不了 0，
于是两个对象都不会析构，形成**循环引用泄漏**。即使程序再也访问不到它们，内存也无法回收。

`weak_ptr` 是“弱引用”：它指向由 `shared_ptr` 管理的对象，但**不增加强引用计数**，因此不会延长对象寿命。
把循环中的一条边改成 `weak_ptr`：

```cpp
struct Node {
    std::shared_ptr<Node> next;    // 正向强引用
    std::weak_ptr<Node> weakNext;  // 反向弱引用，不计数
};

c->next = d;          // D 强计数 +1
d->weakNext = c;      // C 强计数不变
```

外部引用释放后，C 的强计数归零先析构；C 析构时释放 `c->next`，D 的强计数随之归零并析构，循环被打破。
访问 `weak_ptr` 指向的对象时先调用 `lock()`，得到 `shared_ptr`；若对象已销毁则返回空，`expired()` 可判断是否过期。

原则：所有权用 `shared_ptr`，非拥有性的反向/观察关系用 `weak_ptr`，避免强引用成环。

**运行结果**（`src/08_shared_ptr_cycle`）：

```text
=== 1. 两个 shared_ptr 互相引用 ===
离开作用域前：a.use_count = 2，b.use_count = 2
离开作用域后：没有出现 A、B 的析构输出
原因：外部 shared_ptr 释放后，A、B 仍被对方强引用，计数各为 1，永远到不了 0，形成内存泄漏
=== 2. 用 weak_ptr 打破循环 ===
离开作用域前：c.use_count = 1，d.use_count = 2
d->weakNext 是否过期：否
  析构节点 C
  析构节点 D
离开作用域后：C、D 正常析构，weak_ptr 不阻止对象销毁
```

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_new_double_array` | 基础题 1 | 运行时读入 n，`new double[n]` 后求和并 `delete[]` |
| `src/04_array_of_points_copy` | 进阶题 4 | 多文件 ArrayOfPoints，深拷贝构造/赋值，验证无双释放 |
| `src/05_unique_ptr_array` | 进阶题 5 | `unique_ptr<Point[]>` 管理动态对象数组，自动 `delete[]` |
| `src/06_assert_ndebug` | 进阶题 6 | 同一程序分别按普通方式与 `-DNDEBUG` 编译运行 |
| `src/07_dynamic_2d_array` | 挑战题 7 | Matrix 类：`new[]` 构造、逐行 `delete[]`、三法则 |
| `src/08_shared_ptr_cycle` | 挑战题 8 | 复现 shared_ptr 循环泄漏，用 weak_ptr 打破循环 |

# 第 18 次课后作业：指针与 C 字符串

> 题目见 [题目.png](题目.png)。

本次作业覆盖指针的基本操作、`const` 与指针的组合、下标与指针的等价性、C 字符串、函数指针以及
对象指针数组。两个故意展示缺陷的题目分别放在 `src/02_const_pointer_compile_error` 与
`src/06_return_local_compile_error`，目录内有 `说明.md` 记录实际编译诊断，不参与统一编译。

## 基础题（必做）

### 1. 画图说明 int i=3; int *p=&i; *p=5; 后 i 的值

**题目**：画出内存示意图，说明 `int i = 3; int *p = &i; *p = 5;` 执行后 `i` 的值。

**答案**：`i` 是栈上的一个 `int` 对象，`p` 是另一个对象，里面保存 `i` 的地址。`p = &i` 让 `p`
指向 `i`；`*p = 5` 通过地址间接写入 `i` 所在的内存。

```text
假设 &i = 0x61fe44：

        地址 0x61fe44                地址 0x61fe48
     ┌─────────────────┐        ┌─────────────────┐
  i  │        3        │   p    │    0x61fe44     │
     └─────────────────┘        └────────┬────────┘
              ▲                          │
              └──────────────────────────┘
                    p 指向 i

执行 *p = 5 后：

     ┌─────────────────┐        ┌─────────────────┐
  i  │        5        │   p    │    0x61fe44     │
     └─────────────────┘        └─────────────────┘
```

关键点：`*p = 5` 修改的是 `p` 所指向的对象 `i`，`p` 本身保存的地址不变。因此 `i` 从 3 变成 5。

**运行结果**（`src/01_pointer_basic`，地址随每次运行可能不同）：

```text
初始状态：
  i = 3
  p == &i ? 是
  *p = 3
  p 保存的地址 = 0x61fe44
执行 *p = 5 之后：
  i = 5  （i 被间接修改）
  *p = 5
  p 保存的地址不变 = 0x61fe44
```

### 2. 说明 const int *p 与 int * const p 的区别

**题目**：说明 `const int *p` 与 `int * const p` 的区别。

**答案**：两者限制的对象不同，记忆方法是“`const` 离谁近就限制谁”，或从变量名由近及远读。

| 写法 | 名称 | 能否改 `*p` | 能否改 `p` 的指向 |
| --- | --- | --- | --- |
| `const int *p`（等价 `int const *p`） | 指向常量的指针 | 否 | 能 |
| `int * const p` | 常量指针 | 能 | 否 |
| `const int * const p` | 指向常量的常量指针 | 否 | 否 |

```cpp
int i = 1, j = 2;

const int* p1 = &i;
// *p1 = 10;   // 错误：不能通过 p1 改目标
p1 = &j;       // 正确：p1 可以改指向

int* const p2 = &i;
*p2 = 10;      // 正确：可以通过 p2 改目标
// p2 = &j;    // 错误：p2 的指向不能改
```

注意 `const int *p` 中的 `const` 修饰的是 `int`，不是指针；`int * const p` 中的 `const` 修饰的是
指针变量本身。`const` 指针必须在定义时初始化。

**实际编译错误**（`src/02_const_pointer_compile_error`，该目录故意不参与正常编译）：

```text
main.cpp: In function 'int main()':
main.cpp:11:11: error: assignment of read-only location '* p1'
     *p1 = 10;       // 错误 1：assignment of read-only location
           ^~
main.cpp:15:11: error: assignment of read-only variable 'p2'
     p2 = &j;        // 错误 2：assignment of read-only variable 'p2'
           ^
```

### 3. 写出 a[i] 的三种等价写法

**题目**：写出 `a[i]` 的三种等价写法。

**答案**：对数组 `int a[N]` 和指向首元素的指针 `int* p = a`，下面三种写法等价：

```cpp
a[i]        // 下标写法
*(a + i)    // 指针算术写法：a 退化为首元素地址，+i 移动 i 个 int
*(p + i)    // 指针变量写法：p 与 a 指向同一元素
```

此外还有 `i[a]` 也等价，因为 `a[i]` 在语言层面定义为 `*(a + i)`，而加法满足交换律，
`*(a + i)` 与 `*(i + a)` 相同。四种写法访问的是同一个元素。

指针加法按所指类型的大小缩放：`a + i` 的字节地址是 `(char*)a + i * sizeof(int)`。
`*(p + i)` 要求 `p` 指向 `a[0]`（或同一数组内的元素），否则是未定义行为。

**运行结果**（`src/03_subscript_forms`）：

```text
i  a[i]  *(a+i)  i[a]  *(p+i)
0  10  10  10  10
1  20  20  20  20
2  30  30  30  30
3  40  40  40  40
4  50  50  50  50
第 2 个元素：a[2]=30，*(a+2)=30，2[a]=30，*(p+2)=30
```

## 进阶题（熟练）

### 4. 编写 myStrlen(const char *s) 统计 C 字符串长度

**题目**：编写 `myStrlen(const char *s)` 统计 C 字符串长度。

**答案**：C 字符串以 `'\0'` 结尾，长度是首个 `'\0'` 之前的字节数，不包括 `'\0'` 本身。

```cpp
size_t myStrlen(const char* s) {
    const char* p = s;
    while (*p != '\0')
        ++p;
    return static_cast<size_t>(p - s);
}
```

要点：

1. 形参用 `const char*`，表示函数只读字符串，可以接受字符串字面量和 `const` 数据；
2. 用指针相减得到长度，指针必须指向同一数组（字符串内部），这是合法的；
3. 时间复杂度 O(n)，空间 O(1)；
4. 返回 `size_t` 与标准 `strlen` 一致；
5. **前置条件**：`s` 不能是空指针，且必须以 `'\0'` 结尾；函数本身不做空指针检查；
6. 统计的是**字节数**而非“字符数”。对 UTF-8/GBK 编码的中文，一个汉字占多个字节，`strlen` 会按字节计数。

**运行结果**（`src/04_mystrlen`）：

```text
"" 长度 = 0
"a" 长度 = 1
"Hello" 长度 = 5
"Hello, world!" 长度 = 13
"C++" 长度 = 3
与标准 strlen 对比：一致
```

### 5. 用函数指针写一个可切换升/降序的 sort 函数

**题目**：用函数指针写一个可切换升序/降序的 `sort` 函数。

**答案**：把“比较规则”作为参数传入，排序算法本身不变。这是策略模式在 C 风格接口中的典型用法。

```cpp
bool ascending(int a, int b)  { return a < b; }
bool descending(int a, int b) { return a > b; }

// cmp(a, b) 为真表示 a 应排在 b 前面
void sort(int* a, int n, bool (*cmp)(int, int)) {
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - 1 - i; ++j)
            if (!cmp(a[j], a[j + 1]))
                std::swap(a[j], a[j + 1]);
}

sort(a, n, ascending);   // 升序
sort(a, n, descending);  // 降序
```

`bool (*cmp)(int, int)` 是指向“接受两个 int、返回 bool”的函数的指针。也可用类型别名写得更易读：

```cpp
using Compare = bool (*)(int, int);
void sort(int* a, int n, Compare cmp);
```

C++ 中还可以用 `std::function<bool(int,int)>`、lambda 或 `std::sort` 的比较器，但函数指针最轻量、
无额外分配，且能直接指向普通函数。

**运行结果**（`src/05_sort_fp`）：

```text
原始数组：5 2 9 1 7 3
升序排序：1 2 3 5 7 9
降序排序：9 7 5 3 2 1
```

### 6. 解释为什么不能返回局部变量的地址

**题目**：解释为什么不能返回局部变量的地址。

**答案**：局部变量具有自动存储期，存放在函数栈帧中。函数返回时栈帧被销毁，局部变量的生命周期结束；
返回的地址指向一块已经失效的内存，成为**悬空指针**。调用者再解引用它就是未定义行为：可能读到旧值，
也可能读到被其他函数调用覆盖的垃圾数据，优化级别、编译器、运行环境不同，结果都可能不同。

```cpp
int* bad() {
    int x = 42;
    return &x;   // 返回后 x 已不存在
}
```

本机 GCC 8.1 对这段代码给出警告（注意：是警告而非错误，程序仍能编译，所以更容易埋下隐患）：

```text
main.cpp: In function 'int* makeLocal()':
main.cpp:6:9: warning: address of local variable 'x' returned [-Wreturn-local-addr]
     int x = 42;
         ^
```

正确做法：

1. 直接按值返回：`int good() { return 42; }`；
2. 返回 `static` 变量的地址（生命周期贯穿程序，但要注意线程安全和共享状态）；
3. 由调用者提供缓冲区，函数往里写；
4. 动态分配并明确所有权（`new` 配合 `unique_ptr`），或用容器按值返回。

**说明**：该示例放在 `src/06_return_local_compile_error/` 并附 `说明.md`，不参与统一编译，避免把未定义行为
混入正常程序。

## 挑战题（拓展）

### 7. 用对象指针数组管理 5 个 Point，按 x 排序输出

**题目**：用对象指针数组管理 5 个 `Point`，按 `x` 排序输出。

**答案**：对象数组 `pts` 存放对象本身，指针数组 `ptr` 只存放每个对象的地址。排序时交换的是指针，
对象在内存中的位置不变；对大型对象而言，这比搬移整个对象便宜得多，也是多态场景下的常见做法。

```cpp
Point pts[5] = {{3,1}, {1,4}, {5,2}, {2,5}, {4,3}};
Point* ptr[5];
for (int i = 0; i < 5; ++i)
    ptr[i] = &pts[i];

std::sort(ptr, ptr + 5, [](const Point* a, const Point* b) {
    return a->x < b->x;
});

for (int i = 0; i < 5; ++i)
    std::cout << "(" << ptr[i]->x << "," << ptr[i]->y << ") ";
```

注意比较器接收的是 `Point*`，用 `->` 访问成员；排序后通过 `ptr[i]` 访问的才是按 x 升序的对象，
而 `pts[0]` 仍是原来的 `(3,1)`。

**运行结果**（`src/07_point_ptr_array`）：

```text
原始对象顺序：(3,1) (1,4) (5,2) (2,5) (4,3) 
按 x 升序输出：(1,4) (2,5) (3,1) (4,3) (5,2) 
对象数组中 pts[0] 仍是：(3,1)，说明只重排了指针
```

### 8. 分析 char *c[4] 与 char (*c)[4] 的内存差异

**题目**：分析 `char *c[4]` 与 `char (*c)[4]` 的内存差异。

**答案**：二者的结合优先级不同，含义完全不同。

```text
char *c[4]       // [] 优先级高于 *：c 是数组，含 4 个 char* 元素
char (*c)[4]     // 括号强制 * 先结合：c 是指针，指向 char[4]
```

| 写法 | 类型 | x64 下 sizeof | 含义 |
| --- | --- | --- | --- |
| `char *c[4]` | `char*[4]` | 32 字节（4×8） | 4 个独立指针，可分别指向不同字符串 |
| `char (*c)[4]` | `char (*)[4]` | 8 字节 | 一个指针，指向一块 4 字节的字符数组 |

```text
char *c[4]：                    char (*c)[4]：
┌──────────┐                   ┌──────────┐
│ c[0] ────┼──→ "abc"          │    ●─────┼──→ ┌────┬────┬────┬────┐
├──────────┤                   └──────────┘    │ 'C'│ '+'│ '+'│'\0'│
│ c[1] ────┼──→ "de"                           └────┴────┴────┴────┘
├──────────┤                        *c 就是整个 char[4]
│ c[2] ────┼──→ ...
├──────────┤
│ c[3] ────┼──→ ...
└──────────┘
```

要点：

1. `c[0]` 的类型是 `char*`（8 字节），`*c` 的类型是 `char[4]`（4 字节）；
2. 对 `char (*c)[4]`，`c + 1` 前进 4 字节（一个 `char[4]`），而对 `char *c[4]` 的数组名做指针算术
   会退化为 `char**`，`+1` 前进 8 字节（一个指针）；
3. `char *c[4]` 常用来表示“一组字符串”，类似 `argv`；`char (*c)[4]` 常用来指向二维字符数组的行，
   例如 `char lines[10][4]; char (*p)[4] = lines;`；
4. 作函数形参时，`char *c[4]` 退化为 `char**`，`char (*c)[4]` 保持为指向 `char[4]` 的指针。

**运行结果**（`src/08_ptr_vs_array`）：

```text
sizeof(char*[4])      = 32 字节（数组本身）
sizeof(char(*)[4])    = 8 字节（一个指针）
sizeof(*d)            = 4 字节（它指向的 char[4]）
sizeof(c[0])          = 8 字节（一个 char*）
sizeof(c)/sizeof(c[0]) = 4 个元素
d 指向的字符串：C++
c[0] 指向的字符串：C++
两者首地址相同：是
```

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_pointer_basic` | 基础题 1 | 打印 `i`、`&i`、`p`、`*p`，演示 `*p = 5` 的效果 |
| `src/02_const_pointer_compile_error` | 基础题 2 | 故意误用两种 const 指针，附真实编译错误 |
| `src/03_subscript_forms` | 基础题 3 | 对比 `a[i]`、`*(a+i)`、`i[a]`、`*(p+i)` |
| `src/04_mystrlen` | 进阶题 4 | 自实现 `myStrlen` 并与标准 `strlen` 对比 |
| `src/05_sort_fp` | 进阶题 5 | 函数指针参数切换升序/降序 |
| `src/06_return_local_compile_error` | 进阶题 6 | 返回局部变量地址，附实际 `-Wreturn-local-addr` 警告 |
| `src/07_point_ptr_array` | 挑战题 7 | 对象指针数组按 x 排序，验证对象本身未移动 |
| `src/08_ptr_vs_array` | 挑战题 8 | 打印两种声明的 sizeof，演示内存布局差异 |

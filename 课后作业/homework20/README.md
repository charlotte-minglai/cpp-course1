# 第 20 次课后作业：vector 容器

> 题目见 [题目.png](题目.png)。

本次作业围绕 `std::vector` 的声明与遍历、`size()` 与 `sizeof` 的区别、范围 `for`、用 vector 替代
动态数组、二维 vector，以及 `sort` 和 `push_back` 扩容机制。所有程序均用
`g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK` 编译并实际运行。

## 基础题（必做）

### 1. 声明存 100 个学生成绩的 vector<double> 并求最高分

**题目**：声明一个存放 100 个学生成绩的 `vector<double>`，并求最高分。

**答案**：

```cpp
#include <vector>
#include <algorithm>

std::vector<double> scores(100);        // 100 个元素，值初始化为 0.0
for (int i = 0; i < 100; ++i)
    scores[i] = /* 成绩 */;

double best = scores[0];
for (double s : scores)
    if (s > best) best = s;

// 或者用算法：
double best2 = *std::max_element(scores.begin(), scores.end());
```

要点：

1. `vector<double> scores(100)` 的括号表示“元素个数”，会创建 100 个值初始化的 `double`（0.0）；
   若写 `vector<double> scores{100}`，则是含一个元素 100.0 的列表初始化，两者含义不同；
2. `size()` 返回 `size_t`，与 `int` 比较时注意符号；
3. `max_element` 返回迭代器，需解引用取值；空 vector 时它返回 `end()`，不能直接解引用，应先判空。

本程序用固定公式生成 100 个 55.0～100.0 之间的成绩，保证每次运行结果一致。

**运行结果**（`src/01_grades_max`）：

```text
成绩个数：100
前 10 个成绩：55 58.7 62.4 66.1 69.8 73.5 77.2 80.9 84.6 88.3
循环求得的最高分：99.6
max_element 求得的最高分：99.6
```

### 2. arr.size() 与 sizeof(arr)/sizeof(arr[0]) 对 vector 为何不等？

**题目**：`arr.size()` 与 `sizeof(arr)/sizeof(arr[0])` 对 `vector` 为何不相等？

**答案**：因为 `vector` 对象本身不直接存放元素，元素放在堆上，对象内只保存管理信息（通常是指向
起始位置、结束位置、容量末尾的三个指针）。

- `arr.size()` 是运行期查询，返回**当前元素个数**；
- `sizeof(arr)` 是编译期常量，返回 **vector 对象本身**占用的字节数（本机 libstdc++ x64 为 24 字节 = 3 个指针）；
- `sizeof(arr[0])` 是单个元素的字节数（`int` 为 4）；
- 所以 `sizeof(arr)/sizeof(arr[0])` 得到 24/4 = 6，与元素个数 10 毫无关系，这个比值没有意义。

普通数组则不同：`int raw[10]` 的 10 个元素就连续存放在数组对象内部，`sizeof(raw)` 是 40 字节，
因此 `sizeof(raw)/sizeof(raw[0])` 确实等于元素个数。这也是“数组名退化”后该公式失效、而 vector
必须用 `size()` 的原因。

补充：`vector` 的 `sizeof` 在同一标准库实现下是固定的，与元素个数、`capacity` 都无关；
不同标准库（libstdc++/libc++/MSVC）可能不同，所以不要依赖具体数值。

**运行结果**（`src/02_vector_sizeof`）：

```text
arr.size() = 10（实际元素个数）
sizeof(arr) = 24 字节（vector 对象本身）
sizeof(arr[0]) = 4 字节
sizeof(arr)/sizeof(arr[0]) = 6（不是元素个数）
对照普通数组：sizeof(raw)/sizeof(raw[0]) = 10（确实是元素个数）
vector 的元素存放在堆上，对象内部通常只有三个指针：起始地址、结束地址、容量末尾
```

### 3. 写出范围 for 遍历 vector<int> 并把每个元素乘 2 的语句

**题目**：写出用范围 `for` 遍历 `vector<int>` 并把每个元素乘 2 的语句。

**答案**：

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};

for (int& x : v) {     // 必须用引用，x 才是元素的别名
    x *= 2;
}
```

关键点：

1. 若写成 `for (int x : v)`，`x` 是元素的**副本**，修改 `x` 不会影响 vector 中的元素；
2. 想修改元素必须用 `int&` 或 `auto&`；只读遍历用 `const auto&` 可避免拷贝；
3. 范围 `for` 本质上是迭代器遍历的语法糖，`v` 在循环期间不应被改变大小（`push_back` 可能导致迭代器失效）。

**运行结果**（`src/03_range_for_multiply`，同时演示值传递无效）：

```text
原始元素：1 2 3 4 5
每个元素乘 2 后：2 4 6 8 10
用值传递再乘 2（无效）：2 4 6 8 10
```

## 进阶题（熟练）

### 4. 用 vector<Point> 重写例 6-18 的 ArrayOfPoints 主程序

**题目**：用 `vector<Point>` 重写例 6-18 的 `ArrayOfPoints` 主程序。

**答案**：原版 `ArrayOfPoints` 用 `Point*` + `new[]`/`delete[]` 管理动态数组，需要自己处理析构、
拷贝构造和赋值。改用 `vector<Point>` 后，内存管理全部交给容器，类只需保留接口：

```cpp
class ArrayOfPoints {
public:
    explicit ArrayOfPoints(int n) : points_(static_cast<size_t>(n)) {}

    Point& element(int i) { return points_.at(static_cast<size_t>(i)); }
    const Point& element(int i) const { return points_.at(static_cast<size_t>(i)); }
    int size() const { return static_cast<int>(points_.size()); }

    void push_back(const Point& p) { points_.push_back(p); }

private:
    std::vector<Point> points_;
};
```

与原版相比：

1. 不需要写析构函数、拷贝构造、拷贝赋值，vector 自动深拷贝并在析构时释放；
2. `at()` 带越界检查，越界抛 `std::out_of_range`，比裸指针的 `points_[i]` 更安全；
3. 可以随时 `push_back` 扩容，长度不再固定；
4. `Point` 需要可拷贝（本例满足），vector 扩容时会搬移/拷贝元素。

**运行结果**（`src/04_vector_point`）：

```text
a.size() = 4
元素：(1,10) (2,20) (3,30) (4,40) 
下标访问第 0 个点：(1,10)
```

### 5. 将例 6-2 rowSum 改造为接受 vector<vector<int>> 的版本

**题目**：将例 6-2 的 `rowSum` 改造为接受 `vector<vector<int>>` 的版本。

**答案**：原版 `rowSum` 既需要数组指针又需要行数，还会把结果写回输入数组。vector 版本可以只接收
一个常引用，返回行和：

```cpp
std::vector<int> rowSum(const std::vector<std::vector<int>>& a) {
    std::vector<int> sums;
    sums.reserve(a.size());
    for (const auto& row : a) {
        int s = 0;
        for (int v : row) s += v;
        sums.push_back(s);
    }
    return sums;
}
```

要点：

1. 形参用 `const&`，避免整个二维 vector 的拷贝，同时承诺不修改输入（对应第 17 次作业挑战题 8 的 const 障碍）；
2. 不需要额外传行数，`a.size()` 自带；
3. 每行长度可以不同，天然支持“锯齿数组”；
4. 返回 `vector<int>` 按值返回，现代编译器会做 RVO/移动，开销很小；
5. `reserve(a.size())` 预分配，避免多次扩容。

**运行结果**（`src/05_rowsum_vector`）：

```text
原始二维 vector：
  行 0: 1 2 3 4
  行 1: 2 3 4 5
  行 2: 3 4 5 6
各行元素之和：
  第 0 行 sum = 10
  第 1 行 sum = 14
  第 2 行 sum = 18
不等长行之和：1 5 15
```

## 挑战题（拓展）

### 6. 用 vector<string> 存储 5 位同学姓名，按字典序排序输出（预习 sort）

**题目**：用 `vector<string>` 存储 5 位同学姓名，按字典序排序输出（预习 `sort`）。

**答案**：

```cpp
#include <vector>
#include <string>
#include <algorithm>

std::vector<std::string> names = {"Zhaoliu", "Lisi", "Wangwu", "Zhangsan", "Chenqi"};
std::sort(names.begin(), names.end());   // 默认用 operator<，即字典序升序

for (const auto& name : names)
    std::cout << name << '\n';
```

要点：

1. `std::sort` 位于 `<algorithm>`，接受一对迭代器，默认按 `operator<` 升序，平均/最坏 O(n log n)；
2. `std::string` 的 `operator<` 按**字典序**逐字符比较字符编码值。本例都是 ASCII 字母，结果与英文词典一致；
3. 大小写敏感：`'Z'(90) < 'a'(97)`，所以大写字母会排在小写字母之前；若要忽略大小写需自定义比较器；
4. 中文姓名按 UTF-8/GBK 的字节序排序，不等于拼音序；需要拼音序时应使用排序键或本地化比较（如 `std::collate`）。
   本机源码/终端使用 GBK 执行字符集，中文排序结果依赖编码，不建议拿中文名直接演示“字典序”；
5. 需要降序时写 `std::sort(names.begin(), names.end(), std::greater<std::string>());`。

**运行结果**（`src/06_sort_names`）：

```text
排序前：Zhaoliu Lisi Wangwu Zhangsan Chenqi
排序后：Chenqi Lisi Wangwu Zhangsan Zhaoliu
说明：sort 默认升序，比较的是字符串的字典序（逐字符比较编码值）
```

### 7. 查资料：vector 的 push_back 与 capacity 扩容机制

**题目**：查阅资料，说明 `vector` 的 `push_back` 与 `capacity` 扩容机制。

**答案**：

1. **size 与 capacity**：`size()` 是当前元素个数，`capacity()` 是不重新分配内存时最多能容纳的元素个数。
   通常 `capacity() >= size()`。
2. **push_back 的均摊 O(1)**：当 `size() < capacity()` 时，`push_back` 直接在末尾构造元素，O(1)；
   当 `size() == capacity()` 时，vector 必须重新分配一块更大的内存，把旧元素搬过去（拷贝或移动），
   再销毁旧元素、释放旧内存，这一次是 O(n)。
3. **几何式增长**：为了摊还成本，标准库按固定倍数增长。libstdc++（本机 GCC 8.1）按 **2 倍**增长：
   0 → 1 → 2 → 4 → 8 → 16 → …；MSVC 通常按 1.5 倍。标准只要求“均摊常数”，不规定具体倍数。
   连续 n 次 `push_back` 的总搬运次数是 O(n)，均摊到每次是 O(1)。
4. **迭代器失效**：扩容后元素被搬到新内存，所有指向旧内存的迭代器、指针、引用都会失效；即使没有扩容，
   `push_back` 也可能使尾后迭代器失效。因此不要在遍历时随意 `push_back`。
5. **reserve 预分配**：若已知大致元素个数，先 `v.reserve(n)` 可避免多次扩容和搬运；`reserve` 只改变
   capacity，不改变 size。
6. **capacity 不会自动缩小**：`clear()` 或 `erase()` 只减少 size，capacity 保持不变；`shrink_to_fit()`
   请求释放多余容量，但只是非强制建议。
7. **异常安全**：扩容时若元素移动/拷贝抛出异常，标准库保证 vector 仍处于有效状态（强保证取决于元素类型的
   移动构造是否 `noexcept`）。

本程序从空 vector 开始连续 `push_back` 100 次，打印每次容量变化，可以清楚看到 1、2、4、8、…、128 的倍增过程。

**运行结果**（`src/07_capacity_growth`）：

```text
初始 size = 0，capacity = 0
push_back(1) 后：size = 1，capacity = 1
push_back(2) 后：size = 2，capacity = 2
push_back(3) 后：size = 3，capacity = 4
push_back(5) 后：size = 5，capacity = 8
push_back(9) 后：size = 9，capacity = 16
push_back(17) 后：size = 17，capacity = 32
push_back(33) 后：size = 33，capacity = 64
push_back(65) 后：size = 65，capacity = 128
最终 size = 100，capacity = 128
扩容时旧元素被搬到新内存，所有迭代器/引用/指针都会失效
reserve(256) 后 capacity = 256
```

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_grades_max` | 基础题 1 | 100 个 `double` 成绩，循环与 `max_element` 两种求最高分 |
| `src/02_vector_sizeof` | 基础题 2 | 对比 `size()` 与 `sizeof` 比值，并对照普通数组 |
| `src/03_range_for_multiply` | 基础题 3 | 引用版范围 for 乘 2，附值传递无效的反例 |
| `src/04_vector_point` | 进阶题 4 | 用 `vector<Point>` 重写 ArrayOfPoints 接口 |
| `src/05_rowsum_vector` | 进阶题 5 | `vector<vector<int>>` 版 rowSum，支持不等长行 |
| `src/06_sort_names` | 挑战题 6 | `vector<string>` + `std::sort` 字典序排序 |
| `src/07_capacity_growth` | 挑战题 7 | 观察 push_back 的容量倍增与 reserve 效果 |

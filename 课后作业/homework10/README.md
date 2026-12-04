# 第 10 次课后作业：类型别名、auto 与 decltype

> 题目见 [题目.png](题目.png)。

本次作业所有程序都用 MinGW-w64 g++ 8.1.0、`-std=c++17 -Wall -Wextra -fexec-charset=GBK` 实际编译运行，粘贴的是真实输出。涉及 C++20 的写法会单独注明，本机 GCC 8.1 不支持，只给出标准写法和 C++17 替代验证。

## L1 · 必做

### 1. 把 §2.5.1 例 2 的 typedef 改写为 using

**题目**：把教材 §2.5.1 例 2 中用 `typedef` 定义的类型别名改写为 `using`。

**答案**：教材 §2.5.1 例 2 用 `typedef` 给已有类型起别名。按该例涉及的形式，下面整理四类常见别名：普通类型、函数指针、数组类型、结构体类型。改写规则是 `typedef 原类型 别名;` → `using 别名 = 原类型;`，别名始终写在等号左边，可读性更好。

```cpp
// typedef 版本
typedef unsigned long long IDType;
typedef int (*BinaryOp)(int, int);
typedef int IntArray10[10];
struct Point { int x; int y; };
typedef Point PointAlias;

// using 版本（一一对应）
using IDType2 = unsigned long long;
using BinaryOp2 = int (*)(int, int);
using IntArray10_2 = int[10];
using PointAlias2 = Point;
```

两者语义完全相同，`std::is_same<IDType, IDType2>::value` 为真。函数指针别名的括号不能省：`using BinaryOp2 = int (*)(int, int);` 中 `(* )` 表示“指向函数的指针”；若写成 `int (int, int)` 就变成了函数类型。

**运行结果**（`src/01_typedef_to_using`）：

```text
IDType 与 IDType2 是同一类型吗？是
id = 2025302183225，sizeof(IDType) = 8
op(2, 3) = 5，op2(9, 4) = 5
arr[9] = 9，arr2[9] = 18，sizeof(IntArray10) = 40
PointAlias2 q = (1, 2)
四种写法都用 using 重写后，语义与 typedef 完全一致。
```

### 2. 写 5 个自定义类型别名

**题目**：自己设计并使用 5 个类型别名。

**答案**：好的别名不只是缩短类型名，更要表达业务语义。本例的 5 个别名：

```cpp
using Celsius = double;                 // 温度，带单位语义
using StudentId = unsigned long long;   // 学号
using Scores = std::vector<int>;        // 一组成绩
using Callback = void (*)(int);         // 事件回调
using Point = std::pair<int, int>;      // 二维坐标
```

好处：函数签名 `double toFahrenheit(Celsius c)` 比 `double toFahrenheit(double c)` 更能说明参数单位；`total(const Scores&)` 比 `total(const std::vector<int>&)` 更能说明这是成绩集合；以后把学号改成字符串类型，只需改别名一处。

**运行结果**（`src/02_alias_five`）：

```text
Celsius 26.5 = Fahrenheit 79.7
StudentId = 2025302183225
Scores 总分 = 252
  回调收到事件码 200
Point = (3, 4)
别名让意图更清楚：Celsius 比裸 double 更能说明单位，Scores 比 vector<int> 更能说明含义。
```

### 3. auto 类型推断 5 题

**题目**：给出 5 个 `auto` 推断的例子并说明推断结果。

**答案**：

| 序号 | 代码 | 推断结果 | 规则 |
| --- | --- | --- | --- |
| 1 | `auto a = 10;` | `int` | 整数字面量是 `int`。 |
| 2 | `auto b = 3.14f;` | `float` | 字面量后缀 `f` 决定是 `float`，没有后缀才是 `double`。 |
| 3 | `const int ci = 7; auto c = ci; auto& d = ci;` | `c` 是 `int`，`d` 是 `const int&` | `auto` 丢弃顶层 const 和引用；`auto&` 保留 const。 |
| 4 | `int arr[3]; auto p = arr;` | `int*` | 数组在大多数表达式里退化为首元素指针，`auto` 按退化后的类型推断。 |
| 5 | `auto lst = {1, 2, 3};` | `std::initializer_list<int>` | 花括号列表用 `auto` 推断时要求所有元素同类型，得到 `initializer_list`。 |

补充：`auto` 不会推导出引用（除非写 `auto&`），也不会保留顶层 const（除非写 `const auto`）；需要“原样保留”时可以用 `decltype(auto)`（C++14 起支持，本机可用）。

**运行结果**（`src/03_auto_quiz`）：

```text
1) auto a = 10           -> int，值 10
2) auto b = 3.14f        -> float，值 3.14
3) auto c = ci           -> int，值 7
   auto& d = ci          -> const int&，值 7
4) auto p = arr          -> int*，*p = 1
5) auto lst = {1,2,3}    -> std::initializer_list<int>，元素个数 3
```

程序里每个结论都配了 `static_assert(std::is_same<...>::value, ...)`，编译通过即证明推断结果正确。

### 4. decltype 推断 5 题

**题目**：给出 5 个 `decltype` 推断的例子并说明结果。

**答案**：

| 序号 | 代码 | 结果 | 规则 |
| --- | --- | --- | --- |
| 1 | `int x; decltype(x)` | `int` | 未加括号的变量名，得到变量的声明类型。 |
| 2 | `decltype((x))` | `int&` | 加括号后 `(x)` 是左值表达式，`decltype` 对左值给出 `T&`。 |
| 3 | `const int cx; decltype(cx)` | `const int` | 保留 const 限定。 |
| 4 | `int f(); decltype(f())` | `int` | 函数调用表达式，只看返回类型；`f()` 处于不求值语境，不会真的调用。 |
| 5 | `int& g(); decltype(g())` | `int&` | 返回引用的函数，结果也是引用。 |

最容易错的是 `decltype(x)` 与 `decltype((x))`：前者是“变量声明类型”，后者是“表达式类型”。成员访问同理：`decltype(s.m)` 是 `int`，`decltype((s.m))` 是 `int&`。

**运行结果**（`src/04_decltype_quiz`）：

```text
1) decltype(x)      -> int，a = 42
2) decltype((x))    -> int&，b = 100
3) decltype(cx)     -> const int，c = 7
4) decltype(f())    -> int，d = 9
5) decltype(g())    -> int&，e = 100
s.m = 5，decltype(s.m) 是 int，decltype((s.m)) 是 int&
最后 x = 100（通过 b 改成 100）
```

## L2 · 进阶

### 5. 用 using 写模板别名

**题目**：用 `using` 定义带模板参数的别名。

**答案**：`typedef` 不能带模板参数，`using` 可以：

```cpp
template <typename T> using Vec = std::vector<T>;
template <typename T> using Matrix = std::vector<Vec<T>>;
template <typename K, typename V> using Dict = std::map<K, V>;
template <typename T> using Ptr = std::shared_ptr<T>;
```

`Vec<int>` 与 `std::vector<int>` 是同一类型（`is_same` 为真）。模板别名常用于简化长类型、给容器组合起业务名字；它本质上是“别名”，不是新类型，所以不能像类模板那样特化，也不能前向声明。

**运行结果**（`src/05_template_alias`）：

```text
Matrix<int> 2 行 3 列：
1 2 3 
4 5 6 
Vec<string> 元素：珞珈 东湖 
Dict<string,int>：alice = 20，bob = 21
Ptr<int> 指向 42，引用计数 1
typedef 无法给模板起带参数的别名，using 可以；但别名模板不能被特化。
```

### 6. 用 auto 重写 for 循环

**题目**：把传统的下标/迭代器 for 循环改写成使用 `auto` 的形式。

**答案**：常见五种写法：

```cpp
for (const auto& name : names) { ... }       // 只读，避免拷贝
for (auto& name : names) { name += "!"; }    // 要修改原元素
for (const auto& kv : ages) { ... }          // map 的 pair<const K, V>
for (const auto& [name, age] : ages) { ... } // C++17 结构化绑定
for (auto it = nums.begin(); it != nums.end(); ++it) { ... }
```

关键区别：`for (auto x : v)` 每次拷贝一个元素，改 `x` 不影响容器；要修改必须写 `auto&`。只读遍历大对象时写 `const auto&`，既避免拷贝又表明不修改。

**运行结果**（`src/06_auto_for_loop`）：

```text
1) 只读遍历：luojia eastlake cherry 
2) 修改后：luojia! eastlake! cherry! 
3) map 遍历：alice=20 bob=21 
4) 结构化绑定：alice:20 bob:21 
5) 迭代器循环后：2 4 6 8 
注意：for (auto x : v) 改的是副本，原容器仍是 luojia!
```

### 7. 用 decltype 求 lambda 的类型

**题目**：如何取得一个 lambda 表达式的类型？

**答案**：每个 lambda 表达式都会生成一个**唯一的、匿名的闭包类类型**，程序员写不出这个类型的名字，但可以用 `decltype` 取得：

```cpp
auto add = [](int a, int b) { return a + b; };
decltype(add) addCopy = add;   // 用同一闭包类型再定义一个对象
const auto& addRef = add;      // 引用
```

要点：

1. `decltype(add)` 与 `add` 的类型完全相同，可以拷贝构造；不同的 lambda（如 `add` 和 `mul`）类型不同，不能互相赋值。
2. C++20 之前，闭包类型没有默认构造函数，`decltype(add) another;` 会编译错误；只能拷贝/移动构造。C++20 起，**无捕获**的 lambda 闭包类型才可以默认构造。本机 GCC 8.1 只支持 C++17，所以程序里没有写这一句。
3. 需要把 lambda 存进容器、作为函数参数写出明确类型时，通常用 `std::function<...>` 做类型擦除，代价是可能的内存分配和间接调用。

**运行结果**（`src/07_decltype_lambda`）：

```text
add(2, 3)      = 5
addCopy(4, 5)  = 9
addRef(6, 7)   = 13
mul(2, 3)      = 6
std::function 包装后 f(8, 9) = 17
sizeof(add) = 1（无捕获的 lambda 通常占 1 字节）
C++20 起无捕获 lambda 可默认构造：decltype(add) another; 但本机 GCC 8.1 只支持 C++17，不能这样写。
```

### 8. 解释 5 段代码的输出类型

**题目**：解释 5 段代码的输出类型。

**答案**：

| 代码 | 类型 | 结果 | 解释 |
| --- | --- | --- | --- |
| `auto a = 5;` | `int` | 5 | 整数字面量。 |
| `auto b = 5 / 2;` | `int` | 2 | 两个 int 相除，做整数除法，小数部分丢弃。 |
| `auto c = 5 / 2.0;` | `double` | 2.5 | 一个操作数是 double，按常规算术转换提升为 double 除法。 |
| `decltype((a)) d = a;` | `int&` | 引用 a | 括号使 `(a)` 成为左值表达式，decltype 给出 `int&`。 |
| `const auto& e = a * 2;` | `const int&` | 10 | 绑定到临时 int，const 引用延长临时对象寿命。 |

程序里用 `static_assert` 验证了全部 5 个类型；`d = 50` 后 `a` 也变成 50，证明 `d` 确实是引用。

**运行结果**（`src/08_five_snippets`）：

```text
1) auto a = 5;            a 的类型 = int，初值 = 5
2) auto b = 5 / 2;        b 的类型 = int，值 = 2（整数除法）
3) auto c = 5 / 2.0;      c 的类型 = double，值 = 2.5
4) decltype((a)) d = a;   d 的类型 = int&，d = 50，a = 50
5) const auto& e = a*2;   e 的类型 = const int&，值 = 10
```

## L3 · 挑战

### 9. 用 auto 写通用「print anything」函数

**题目**：实现一个能打印任意类型（包括容器）的通用函数。

**答案**：C++17 下用“可变参数模板 + 重载 + 折叠表达式”实现：

```cpp
template <typename T> void printValue(const T& value);                 // 普通类型
template <typename T> void printValue(const std::vector<T>& values);   // vector
template <typename A, typename B> void printValue(const std::pair<A,B>& p);
template <typename K, typename V> void printValue(const std::map<K,V>& m);

template <typename... Args>
void printAnything(const Args&... args) {
    bool first = true;
    auto one = [&](const auto& value) {
        if (!first) std::cout << " | ";
        printValue(value);
        first = false;
    };
    (one(args), ...);   // C++17 折叠表达式
    std::cout << "\n";
}
```

设计要点：

- `printValue` 用重载分派：vector、pair、map 有专门版本，其他类型走 `operator<<`；vector 内部递归调用 `printValue`，所以 `vector<vector<int>>` 也能打印。
- `printAnything` 接受任意个参数，用逗号折叠表达式依次调用；`first` 控制分隔符。
- 若用 C++20，可以写缩写函数模板，更短。标准写法如下（本机 GCC 8.1 不支持，仅展示；`printValue` 的重载与 C++17 版相同）：

  ```cpp
  // C++20：const auto&... 是缩写函数模板，等价于带模板参数的可变参数模板
  void printAnything(const auto&... args) {
      bool first = true;
      auto one = [&](const auto& value) {
          if (!first) std::cout << " | ";
          printValue(value);
          first = false;
      };
      (one(args), ...);
      std::cout << "\n";
  }
  ```

  本机只能用上面的 C++17 版本验证运行结果；C++20 写法未在本机编译。

**运行结果**（`src/09_print_anything`）：

```text
42
42 | 3.14 | hello
C 字符串 | A | 1
[1, 2, 3]
[珞珈, 东湖]
(1, one)
{alice=20, bob=21}
7 | [8, 9] | (10, 11)
C++20 可写成 void printAnything(const auto&... args)，本机 GCC 8.1 不支持缩写函数模板，这里用 C++17 的可变参数模板实现。
```

### 10. 让 Cursor 写一个 Matrix 类（AI 版 vs 手写版）

**题目**：让 AI 工具写一个矩阵类，并与自己手写的版本比较。

**答案**：按“AI/Cursor 写一份”的要求，提供了两个独立目录：

- `src/10_matrix_ai`：模拟 AI 生成风格——模板类、`operator+`/`operator*`/`operator<<` 重载、`initializer_list` 构造、转置、单位阵、`std::invalid_argument` 维度检查、较完整的注释。
- `src/10_matrix_hand`：手写风格——固定 `double` 类型、`add()`/`multiply()`/`print()` 三个普通成员函数、`vector<vector<double>>` 存储、最基本的维度检查和异常。

两版都实际编译运行，2×2 矩阵的加法、乘法结果一致：

```text
A + B =        A * B =
6 8            19 22
10 12          43 50
```

AI 版还额外输出了转置和 3 阶单位阵。

| 对比维度 | AI 版（`10_matrix_ai`） | 手写版（`10_matrix_hand`） |
| --- | --- | --- |
| 风格 | 模板化、运算符重载、接口现代；注释偏“文档化” | 过程式、函数名直白；代码短 |
| 可读性 | 对熟悉 C++ 的人很自然，`A + B`、`A * B` 一目了然；但模板报错信息长，初学者不易读 | 一眼能看懂每一步；调用处写 `a.add(b)`，语义稍啰嗦 |
| 正确性 | 加减乘、转置、单位阵均正确；构造时检查每行长度，运算符检查维度；`at()` 使用 `vector::at` 做下标检查 | 加乘正确；维度检查有；下标也用 `at()`；没有转置/单位阵 |
| 复用性 | 高：元素类型可换 `int`/`double`/`long long`，甚至自定义数值类型 | 低：写死 `double`，换类型要复制代码 |
| 风险点 | 代码更长；模板与 `initializer_list` 的细节多，AI 容易写出依赖未声明名字或维度约定不一致的版本，必须编译验证 | 功能少但可控；扩展时容易重复劳动 |

结论：AI 版在“功能完整度、泛型能力、接口表达力”上更好，但需要人工检查模板细节和边界条件；手写版在“可读性、可维护性、教学演示”上更稳。实际项目中可以先用 AI 版起骨架，再补测试和边界检查。

**运行结果**（`src/10_matrix_ai`）：

```text
A =
1 2
3 4
B =
5 6
7 8
A + B =
6 8
10 12
A * B =
19 22
43 50
A 的转置 =
1 3
2 4
3 阶单位阵 =
1 0 0
0 1 0
0 0 1
维度检查生效：Matrix: 加法要求维度相同
```

**运行结果**（`src/10_matrix_hand`）：

```text
A =
1 2
3 4
B =
5 6
7 8
A + B =
6 8
10 12
A * B =
19 22
43 50
维度检查生效：add: 维度不同
```

### 11. 把例 2-10 升级为模板函数

**题目**：把教材例 2-10 中“同一算法为不同类型各写一遍”的写法升级为函数模板。

**答案**：教材例 2-10 属于“同一算法为不同类型各写一遍”的写法。下面以三个求最大值的重载函数作为该例的代表形式，分别处理 `int`、`double`、`char`：

```cpp
int maxInt(int a, int b) { return a > b ? a : b; }
double maxDouble(double a, double b) { return a > b ? a : b; }
char maxChar(char a, char b) { return a > b ? a : b; }
```

算法完全相同，只是类型不同，正好用函数模板消除重复：

```cpp
template <typename T>
T maxValue(T a, T b) { return a > b ? a : b; }
```

升级后一份代码支持所有定义了 `>` 的类型，包括 `std::string`。还要注意两个类型不同时的推导问题：`maxValue(3, 4.5)` 无法推导出唯一的 `T`（一个推成 int，一个推成 double），会编译失败。解决办法有两种：

1. 显式指定：`maxValue<double>(3, 4.5)`；
2. 写两个类型参数的模板，用 `std::common_type` 求公共类型：

```cpp
template <typename T, typename U>
typename std::common_type<T, U>::type maxMixed(T a, U b);
```

模板的代价是：错误信息变长、模板定义通常要放在头文件中、不同类型混用时需要额外设计。对只有两三个类型的简单场景，重载也完全可以接受。

**运行结果**（`src/11_generic_example_2_10`）：

```text
原重载版本：
  maxInt(3, 7)       = 7
  maxDouble(2.5, 1.5)= 2.5
  maxChar('a', 'z')  = z
模板版本：
  maxValue(3, 7)     = 7
  maxValue(2.5, 1.5) = 2.5
  maxValue('a', 'z') = z
  maxValue(string)   = banana
类型不同时使用两个类型参数：
  maxMixed(3, 4.5)   = 4.5（返回 double）
  maxMixed(10, 2.5)  = 10（返回 double）
注意：maxValue(3, 4.5) 无法推导出唯一的 T，会编译失败；需要显式写 maxValue<double>(3, 4.5) 或改用 maxMixed。
```

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_typedef_to_using` | L1 第 1 题 | typedef 四类写法改写为 using |
| `src/02_alias_five` | L1 第 2 题 | 五个带业务语义的类型别名 |
| `src/03_auto_quiz` | L1 第 3 题 | auto 推断 5 题 + static_assert 验证 |
| `src/04_decltype_quiz` | L1 第 4 题 | decltype 推断 5 题 + 括号规则 |
| `src/05_template_alias` | L2 第 5 题 | using 模板别名（Vec/Matrix/Dict/Ptr） |
| `src/06_auto_for_loop` | L2 第 6 题 | 五种 auto for 循环写法 |
| `src/07_decltype_lambda` | L2 第 7 题 | decltype 取 lambda 闭包类型 |
| `src/08_five_snippets` | L2 第 8 题 | 5 段代码的输出类型解释 |
| `src/09_print_anything` | L3 第 9 题 | 可变参数模板 + 折叠表达式通用打印 |
| `src/10_matrix_ai` | L3 第 10 题 | AI/Cursor 风格 Matrix（模板、运算符重载） |
| `src/10_matrix_hand` | L3 第 10 题 | 手写风格 Matrix（固定 double） |
| `src/11_generic_example_2_10` | L3 第 11 题 | 例 2-10 重载升级为函数模板 |

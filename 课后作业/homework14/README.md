# 第 14 次课后作业：常对象、常成员与 const 正确性

> 题目见 [题目.png](题目.png)。

本次作业围绕 `const` 展开：先厘清五类“常类型”、常对象的调用规则和常数据成员的初始化，
再深入 `print() const` 的重载机制、静态常成员的初始化差异，最后用 `mutable` 缓存和
一个 const 正确的 `String` 类做实践。

## 基础题（必会）

### 1. 5 类常类型分别是什么？

**题目**：列举 C++ 中常见的五类“常类型”。

**答案**：`const` 可以修饰变量、对象、成员、函数和引用/指针，课程中通常归纳为五类：

| 类别 | 写法示例 | 含义 |
| --- | --- | --- |
| 常变量 | `const int MAX = 100;` | 值不可修改的普通变量，必须有初值 |
| 常对象 | `const Date today(2026, 12, 4);` | 整个对象只读，只能调用 const 成员函数 |
| 常数据成员 | `const int id;` | 类中每个对象一份、初始化后不可改的成员 |
| 常成员函数 | `double getBalance() const;` | 承诺不修改对象的成员函数，可被常对象调用 |
| 常引用 / 常指针 | `const T& r`、`const T* p`、`T* const p` | 不能通过引用/指针修改目标；指针本身是否可变另论 |

补充区分：

- `const T* p`：指向常量的指针，`*p` 不可改，`p` 可改；
- `T* const p`：常指针，`p` 不可改，`*p` 可改；
- `const T& r`：常引用，常用于函数参数，既避免拷贝又保证不修改实参。

常变量、常对象、常数据成员属于“被 const 修饰的存储实体”；
常成员函数修饰的是隐含的 `this`；常引用/常指针是访问路径上的 const 限定。
五者共同构成 C++ 的 const 正确性体系。

### 2. 常对象能调用哪类成员函数？

**题目**：说明 `const` 对象可以调用哪些成员函数。

**答案**：常对象**只能调用 const 成员函数**，不能调用非 const 成员函数；
构造和析构由编译器在对象生命周期边界调用，不受此限制。

原因：非 const 成员函数的隐含 `this` 类型是 `T* const`，而常对象的地址是 `const T*`，
把 `const T*` 传给 `T* const` 会丢弃 const 限定，编译器直接报错
（真实报错见 `src/05_const_call_compile_error/说明.md`）。

常对象上：

- 可以读任何数据成员；
- 不能写非 `mutable` 数据成员；
- 可以调用 const 成员函数，const 成员函数内部也只能写 `mutable` 成员；
- 若类同时提供 `print()` 与 `print() const`，常对象只能选中 const 版本。

```cpp
const Temperature t2(30.0, 2);
t2.getCelsius();     // OK：const 成员函数
t2.print();          // OK：选中 print() const
// t2.setCelsius(31);// 错误：非 const 成员函数
```

### 3. 常数据成员的初始化方式

**题目**：说明常数据成员如何初始化。

**答案**：常数据成员在对象构造完成后不能再赋值，因此**必须在构造阶段完成初始化**，
常用三种方式：

1. **构造函数初始化列表**（最常用、最通用）：
   ```cpp
   class Temperature {
   public:
       Temperature(double c, int i) : celsius(c), id(i) {}  // id 是 const int
   private:
       double celsius;
       const int id;
   };
   ```
   注意：写在构造函数体内 `id = i;` 是赋值，不是初始化，编译器会报
   “assignment of read-only member”。
2. **C++11 类内默认成员初始化器**（当所有构造函数的初值相同）：
   ```cpp
   const int id = 0;                 // 每个对象默认 0，仍可在初始化列表中覆盖
   ```
3. **静态常数据成员的特殊规则**：
   - 整型 `static const int MAX = 100;` 可在类内给初值，若被 ODR-use（如取地址）
     还需在类外补定义 `const int X::MAX;`；
   - 非整型 `static const double RATE;` 必须在类外定义并初始化；
   - C++17 可用 `inline static constexpr` 在类内直接定义，无需类外定义。

常数据成员的初始化发生在**构造函数初始化列表阶段**，早于构造函数体；
初始化顺序按**成员声明顺序**，与初始化列表书写顺序无关，写反了可能触发 `-Wreorder`。

### 4. `const T&` 作为函数参数的优点

**题目**：说明用 `const T&` 作函数参数的好处。

**答案**：

1. **避免拷贝开销**：传引用只传地址，大对象（字符串、容器、矩阵）不会整体复制，
   比传值 `T` 高效。
2. **保证不修改实参**：`const` 限定使函数内部只能调用 const 接口，
   编译器强制检查，接口语义清晰。
3. **可接受更多实参**：既能绑定非 const 对象，也能绑定 const 对象、临时对象和字面量；
   而 `T&` 不能绑定 const 对象和临时对象。
   ```cpp
   void show(const Temperature& t);   // 可以 show(t1)、show(t2)、show(Temperature(31.0, 3))
   ```
4. **避免切片**：传值时派生类对象按基类拷贝会丢失派生部分；传 `const Base&` 保留动态类型，
   是多态函数的标配写法。
5. **支持重载与泛型**：const 引用参与重载决议，标准库算法、模板普遍要求只读参数用
   `const T&`，这样同一套代码可处理 const 与非 const 实参。
6. **生命周期延长**：const 引用绑定临时对象时，临时对象生命周期延长到引用作用域结束，
   避免悬垂引用。

唯一注意点：对内置小类型（`int`、`double`、指针）传值往往更快，不必强行用 const 引用。

## 进阶题（熟练）

### 5. 例 5-7 中 `print()` 与 `print() const` 的区分依据

**题目**：说明同名 `print()` 与 `print() const` 为什么能共存、调用时如何选择。

**答案**：成员函数末尾的 `const` 是函数类型的一部分，它修饰隐含的 `this` 参数：

- `void print();` 的隐含参数是 `Temperature* const this`；
- `void print() const;` 的隐含参数是 `const Temperature* const this`。

两者的参数列表在“隐含对象参数”的 const 限定上不同，因此构成**合法的重载**，
可以同时存在。调用时的选择依据是**调用表达式中对象的 const 属性**：

| 调用者 | 候选 | 选中 |
| --- | --- | --- |
| 非 const 对象 / 非 const 引用 / 非 const 指针 | 两个都可绑定 | 非 const 版本（更匹配，不需要加 const 转换） |
| const 对象 / const 引用 / const 指针 | 只有 const 版本可绑定 | const 版本 |

```cpp
Temperature t1(25.5, 1);
const Temperature t2(30.0, 2);
t1.print();     // 非 const 版本
t2.print();     // const 版本
```

补充：

- 不能只靠**返回值类型**重载函数，`int f()` 与 `double f()` 会报重定义；
  const 成员函数能重载是因为隐含参数类型真的不同。
- 若只有非 const 版本，常对象无法调用；若只有 const 版本，非 const 对象也能调用，
  但失去了“可修改”的语义。
- 常见设计：const 版本实现核心逻辑，非 const 版本复用 const 版本（如 `operator[]`），
  避免重复代码。

**运行结果**（`src/01_const_members`）：

```text
[非 const print] id=1 温度=25.5C
[非 const print] id=1 温度=25.5C
t1.printCount = 2
[const print] id=2 温度=30C
[const print] id=1 温度=25.5C
[const print] id=2 温度=30C
t1 修改后温度 = 26C
t2 温度仍为 = 30C
```

说明：`t1.print()` 两次都走非 const 版本并把 `printCount` 加到 2；`t2.print()` 走 const 版本；
`show(const Temperature&)` 对 `t1` 也选择 const 版本，因为实参是常引用。

### 6. `void print() const` 中的 `const` 修饰的是什么？

**题目**：解释成员函数末尾 const 的作用对象。

**答案**：它修饰的是**隐含的 `this` 指针所指向的对象**，即把
`Temperature* const this` 变成 `const Temperature* const this`：

- 第一个 const：`this` 指向的对象只读，函数内不能修改非 `mutable` 数据成员；
- 第二个 const（指针本身）：`this` 本身一直不可改，这是隐含的。

它**不是**修饰返回值（那要写成 `const T& f() const` 的前一个 const），
**不是**修饰局部变量，也**不是**修饰参数（参数 const 写在参数前）。

由此产生的规则：

- const 成员函数内部只能读成员，写非 mutable 成员会编译失败；
- const 成员函数可以调用其他 const 成员函数，不能调用非 const 成员函数；
- 末尾 const 参与函数签名，使 `print()` / `print() const` 可以重载；
- 构造函数和析构函数不能加末尾 const（对象尚在构造/正在销毁）；
- 静态成员函数没有 `this`，也不能加末尾 const。

一句话：末尾 const 是“对调用者的承诺”——这个函数不会改变对象的可见状态。

### 7. 静态常数据成员 vs 非静态常数据成员的初始化差异

**题目**：对比两类常数据成员的初始化。

**答案**：

| 对比项 | 静态常数据成员 | 非静态常数据成员 |
| --- | --- | --- |
| 归属 | 属于类，全类只有一份 | 属于每个对象，每个对象一份 |
| 存储 | 静态存储区，程序启动前初始化 | 随对象分配，构造时初始化 |
| 初始化位置 | 一般在类外定义：`const double X::RATE = 0.15;` | 构造函数初始化列表，或 C++11 类内默认成员初始化器 |
| 整型特例 | `static const int MAX = 100;` 可类内给初值；ODR-use 时仍需类外定义 | 无此特例，必须每对象初始化 |
| 构造函数列表 | **不能**在构造函数初始化列表中初始化静态成员 | **必须**（或类内默认值）初始化 |
| 能否用构造参数 | 不能，静态成员与具体对象无关 | 可以，如 `limit(MAX_SIZE + v)` |
| C++17 改进 | `inline static constexpr int MAX = 100;` 可完全在类内定义 | 无变化 |

常见错误：

```cpp
class X {
    static const double RATE = 0.15;   // 错误：非整型 static const 不能类内初始化
    const int id;                      // 若构造函数不初始化，编译错误
};
```

**运行结果**（`src/02_static_const`）：

```text
静态常成员 Widget::MAX_SIZE = 100
静态常成员 Widget::RATE = 0.15
静态常成员地址 &MAX_SIZE = 0x405008
w1.limit = 101，w2.limit = 105
w1.limit 地址 = 0x61fe3c，w2.limit 地址 = 0x61fe34
w1.value 地址 = 0x61fe38，w2.value 地址 = 0x61fe30
sizeof(Widget) = 8 字节
maxSize() = 100
```

说明：`MAX_SIZE` 只有一个地址，`w1.limit` 与 `w2.limit` 地址不同且值随构造参数变化，
直观体现“静态一份、非静态每对象一份”。`RATE` 在类外定义并初始化。

## 挑战题（拓展）

### 8. 为何默认应当把“不修改对象”的成员函数声明为 const？

**题目**：论述 const 成员函数的默认化原则。

**答案**：

1. **const 正确性（const-correctness）**：对象的只读性应当由类型系统表达。函数不修改对象
   就标 const，编译器才能沿着调用链检查“谁在改、谁不该改”，把运行期错误提前到编译期。
2. **常对象/常引用可用**：常对象、`const T&` 参数、`const T*` 指针只能调用 const 成员函数。
   如果 `getBalance()` 忘了加 const，任何持有 `const SavingsAccount&` 的代码都无法读取余额，
   接口可用性大打折扣。
3. **接口自文档化**：看到 `const` 就知道调用无副作用，阅读者不必翻实现；
   这也是“命令与查询分离”（command-query separation）的体现。
4. **支持 const 传播**：一个类常被嵌入其他类、被 `const` 容器/引用持有，
   成员的 const 正确性会向上传播；底层一个函数漏了 const，上层整条链都 const 不了。
5. **泛型与标准库要求**：模板代码常以 `const T&` 接收参数，算法要求只读操作可用；
   漏 const 会导致模板实例化失败。
6. **并发只读安全**：多个线程同时调用 const 成员函数读同一对象是安全的（前提是没有 mutable
   竞争），这为无锁只读共享提供了类型层面的保证。
7. **默认 const、例外 mutable**：设计时先假定成员函数不改对象，确实需要改（缓存、计数、锁）
   才用 `mutable` 或在非 const 接口中做。这样默认最安全，例外显式可见。

实践准则：**能加 const 就加**；只有确实修改对象可见状态（逻辑状态）的函数才不加。
注意区分“逻辑 const”与“物理 const”：缓存更新不改变逻辑值，可用 `mutable` 保持 const。

### 9. `mutable` 关键字存在的意义（C++11 后）

**题目**：解释 mutable 的用途与设计意义。

**答案**：`mutable` 修饰数据成员，表示“即使对象是 const、即使在 const 成员函数中，
这个成员也可以被修改”。它把 **物理 const（二进制位不变）** 与 **逻辑 const（对外可见状态不变）**
分开：

- 对使用者而言，`const` 对象的状态没变（查询结果、余额、字符串内容不变）；
- 对实现而言，需要更新缓存、命中计数、互斥锁、惰性初始化结果等辅助数据。

典型用途：

1. **缓存/记忆化**：`mutable std::map<int, long long> cache;`，`get()` 是 const，
   但首次计算后写入缓存；本作业 `src/03_mutable` 即此用法。
2. **命中/调用计数**：`mutable long long hits;`，统计不影响对象语义。
3. **互斥锁**：`mutable std::mutex mtx;`，const 成员函数也要加锁保护共享读，
   而 `lock()` 会修改 mutex 状态。
4. **惰性初始化**：`mutable bool initialized; mutable Result value;`，第一次查询时才计算。
5. **日志/调试信息**：const 函数记录访问轨迹。

C++11 后 `mutable` 还有第二个用途：**lambda 的 mutable 说明符**，允许修改按值捕获的变量
（`[x]() mutable { ++x; }`），不影响外部的 `x`。二者语义相通：在“逻辑上不变”的语境里
开放对副本/辅助状态的修改。

注意：

- `mutable` 不能修饰静态成员、引用成员、const 成员；
- 滥用会破坏 const 承诺，尤其是多线程下对 mutable 缓存的并发写需要额外同步；
- `mutable` 成员不参与对象的 const 性，所以 const 对象上也能通过 const 接口更新它。

**运行结果**（`src/03_mutable`，常对象 `const Fibonacci fib` 调用 const 的 `get`）：

```text
fib(30) = 832040
第一次查询后: calls=59 hits=28 cached=31
再次 fib(30) = 832040
第二次查询后: calls=60 hits=29
fib(10) = 55
最终: calls=61 hits=30 cached=31
```

说明：`cache/calls/hits` 都是 mutable，所以 const 成员函数 `get()` 能写它们；
第二次查询 `fib(30)` 直接命中缓存，只增加 1 次调用和 1 次命中，验证缓存生效。

### 10. 设计一个 `String` 类，所有只读接口全部 const 修饰

**题目**：实现 const 正确的字符串类。

**答案**：设计原则：

1. **只读接口全部 const**：`size()`、`empty()`、`c_str()`、`at()`、`find()`、`substr()`、
   `operator==`、`operator!=`、`operator<`、`operator+`、`operator<<` 都不修改对象，全部加 const；
2. **写接口保持非 const**：`operator[]` 的可写版本、`operator+=` 修改自身，不加 const；
3. **成对提供 const / 非 const 重载**：`operator[]` 两个版本，非 const 对象得到可写引用，
   常对象得到只读引用；
4. **资源管理遵守三法则**：自定义析构、拷贝构造、拷贝赋值，避免浅拷贝二次释放；
5. **越界检查接口抛异常**：`at()` 抛 `std::out_of_range`，`operator[]` 不检查（与标准库一致）。

`src/04_const_string/main.cpp` 是完整实现，类接口如下：

```cpp
class String {
public:
    String();
    String(const char* s);
    String(const String& other);
    String& operator=(const String& other);
    ~String();

    // 只读接口（全部 const）
    std::size_t size() const;
    bool empty() const;
    const char* c_str() const;
    const char& operator[](std::size_t index) const;
    char at(std::size_t index) const;
    std::size_t find(char ch) const;
    String substr(std::size_t pos, std::size_t count = npos) const;
    bool operator==(const String& rhs) const;
    bool operator!=(const String& rhs) const;
    bool operator<(const String& rhs) const;
    String operator+(const String& rhs) const;

    // 修改接口（非 const）
    char& operator[](std::size_t index);
    String& operator+=(const String& rhs);

    static const std::size_t npos = static_cast<std::size_t>(-1);
private:
    char* data_;
    std::size_t size_;
};
```

关键实现（const 接口不修改成员，只读）：

```cpp
std::size_t String::size() const { return size_; }
bool String::empty() const { return size_ == 0; }
const char* String::c_str() const { return data_; }
const char& String::operator[](std::size_t i) const { return data_[i]; }

bool String::operator==(const String& rhs) const {
    return size_ == rhs.size_ && std::memcmp(data_, rhs.data_, size_) == 0;
}

String String::substr(std::size_t pos, std::size_t count) const {
    if (pos > size_) throw std::out_of_range("String::substr 位置越界");
    std::size_t n = (count < size_ - pos) ? count : (size_ - pos);
    char* buffer = new char[n + 1];      // 复制 [pos, pos+n)，不修改 *this
    std::memcpy(buffer, data_ + pos, n);
    buffer[n] = '\0';
    String result(buffer);
    delete[] buffer;
    return result;
}

String String::operator+(const String& rhs) const {
    String result(*this);   // 拷贝后追加，原对象不变
    result += rhs;
    return result;
}
```

**运行结果**（`src/04_const_string`）：

```text
greeting = Hello，size = 5，empty = false
greeting[1] = e
joined = Hello, World!，size = 13
find('W') = 7
substr(7, 5) = World
String("abc") == String("abc") : true
String("abc") <  String("abd") : true
空串.empty() = true
修改后 joined = hello, World!
常引用 ref[0] = h，ref.size() = 13
捕获异常: String::at 下标越界
```

说明：`const String greeting` 能调用所有只读接口；`joined[0] = 'h'` 走非 const 的
`operator[]`，而 `const String& ref = joined` 后只能读；`at(99)` 抛异常并被捕获。
`operator+` 返回新对象、不修改任一操作数，因此声明为 const 成员函数。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_const_members` | 基础 1–4、进阶 5–6 | 常对象、常数据成员、const T&、print 重载 |
| `src/02_static_const` | 进阶 7 | 静态常成员与非静态常成员的初始化与地址对比 |
| `src/03_mutable` | 挑战 9 | 常对象调用 const 成员函数，mutable 缓存/计数 |
| `src/04_const_string` | 挑战 10 | const 正确的 String 类，只读接口全部 const |
| `src/05_const_call_compile_error` | 基础 2 反例 | 故意编译失败，`说明.md` 记录真实报错，不参与编译 |

编译与运行（每个目录，`05_` 目录除外）：

```bash
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

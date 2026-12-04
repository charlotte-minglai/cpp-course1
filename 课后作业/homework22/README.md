# 第 22 次课后作业：继承方式与访问控制

> 题目见 [题目.png](题目.png)。

本次作业的重点是三种继承方式对基类成员访问属性的改变、`protected` 的边界，以及“公有继承表达 is-a、私有继承/组合表达 has-a”的设计取舍。

## 基础题（必做）

### ① 默写三种继承方式下基类成员的属性变化表

**题目**：默写三种继承方式下基类成员的属性变化表。

**答案**：

设基类成员原本的访问属性为行，继承方式为列，则派生类中该成员的访问属性为：

| 基类中的成员 | `public` 继承 | `protected` 继承 | `private` 继承 |
| --- | --- | --- | --- |
| `public` 成员 | `public` | `protected` | `private` |
| `protected` 成员 | `protected` | `protected` | `private` |
| `private` 成员 | 不可直接访问 | 不可直接访问 | 不可直接访问 |

补充三张“能否访问”的表，避免只背属性而不会用：

**（1）派生类自己的成员函数内部能否访问：**

| 基类成员 | public 继承 | protected 继承 | private 继承 |
| --- | --- | --- | --- |
| public | 能 | 能 | 能 |
| protected | 能 | 能 | 能 |
| private | 不能 | 不能 | 不能 |

也就是说，**无论哪种继承方式，基类的 private 成员在派生类成员函数中都不能直接访问**；public/protected 成员在派生类内部都能访问，只是它们在派生类中的“新属性”不同。

**（2）类外通过派生类对象能否访问：**

| 基类成员 | public 继承 | protected 继承 | private 继承 |
| --- | --- | --- | --- |
| public | 能 | 不能 | 不能 |
| protected | 不能 | 不能 | 不能 |
| private | 不能 | 不能 | 不能 |

**（3）类外能否把“派生类指针/对象”隐式转换成基类指针/引用：**

| 继承方式 | 能否隐式向上转换 |
| --- | --- |
| public | 能 |
| protected | 不能（类外）；派生类内部可以 |
| private | 不能（类外）；派生类内部可以 |

记忆方法：继承方式是一个“上限”——派生类中基类成员的访问级别不会比继承方式更宽松。`public` 继承保持原样，`protected` 继承把 public 压到 protected，`private` 继承把 public/protected 都压到 private；而基类的 private 永远是 private，派生类无法突破。

**运行结果**（`src/01_access_table`，用 `static_assert` 在编译期验证向上转换规则）：

```text
=== inside derived classes ===
[public   ] inside : pub=1, prot=2
[protected] inside : pub=1, prot=2
[private  ] inside : pub=1, prot=2

=== outside: only public inheritance keeps public members public ===
a.pub = 1
Base::showPub, pub=1

=== upcast ===
Base* pa = &a; pa->pub = 1
inside-class conversion: pb->pub=1, pc->pub=1

=== sizeof ===
sizeof(Base)=12, sizeof(PubDerived)=12, sizeof(ProtDerived)=12, sizeof(PrivDerived)=12

static_assert results: public upcast OK, protected/private upcast rejected.
```

程序中的三行 `static_assert` 是编译期证据：

```cpp
static_assert(std::is_convertible<PubDerived *, Base *>::value, "...");
static_assert(!std::is_convertible<ProtDerived *, Base *>::value, "...");
static_assert(!std::is_convertible<PrivDerived *, Base *>::value, "...");
```

若把第二、三行的 `!` 去掉，编译会立即失败，说明 protected/private 继承在类外确实阻断了向上转换。`sizeof` 三者相同，说明访问控制只影响“能否访问”，不改变对象布局——基类子对象照样存在于派生类对象中。

### ② 写出“对象访问 protected 成员”报错的示例代码

**题目**：写出通过对象访问 `protected` 成员导致编译报错的示例代码。

**答案**：

```cpp
class A {
protected:
    int x = 5;
};

int main() {
    A a;
    a.x = 10;                      // 错误：类外不能访问 protected 成员
    std::cout << a.x << std::endl; // 错误：同样不能读取
    return 0;
}
```

`protected` 的含义是“**类本身及派生类的成员函数/友元可以访问，类外的普通代码不可以**”。`main` 不是 `A` 的成员函数，也不是 `A` 的友元，所以即使 `a` 是 `A` 类型的对象，也不能通过 `a.x` 访问。

本机实际编译错误（完整输出见 `src/02_protected_object_access_compile_error/说明.md`）：

```text
main.cpp:11:7: error: 'int A::x' is protected within this context
     a.x = 10;
       ^
main.cpp:6:13: note: declared protected here
     int x = 5;
main.cpp:12:20: error: 'int A::x' is protected within this context
     std::cout << a.x << std::endl;
                    ^
```

正确的访问方式有两种：

1. 在 `A` 的成员函数（或派生类成员函数）中访问 `x`；
2. 在 `A` 中提供 public 的 getter/setter，由成员函数代为读写。

注意：`protected` 并不意味着“派生类对象在类外也能访问”。下面这种写法同样是错的：

```cpp
class B : public A {
public:
    void f() { x = 1; }     // 正确：B 的成员函数内部可以访问继承来的 protected 成员
};

int main() {
    B b;
    b.x = 1;                // 错误：类外仍然不能访问
}
```

## 进阶题（熟练）

### ③ 例 7-1 改为 private 继承后，列出所有会编译报错的语句

**题目**：把教材例 7-1 改为 `private` 继承后，列出所有会编译报错的语句。

**答案**：

例 7-1 的结构是 `class Rectangle : public Point`，`Point` 提供 `initPoint/move/getX/getY`，`Rectangle` 提供 `initRectangle/getW/getH`。把继承方式改为 `private` 后：

```cpp
class Rectangle : private Point {   // 只改这一处
    // ...
};
```

`Point` 的 public 成员 `initPoint/move/getX/getY` 在 `Rectangle` 中都变成 **private**，因此：

| 例 7-1 `main` 中的语句 | 改 private 后 | 原因 |
| --- | --- | --- |
| `Rectangle rect;` | 通过 | 定义派生类对象本身没问题 |
| `rect.initRectangle(2, 3, 20, 10);` | **通过** | `initRectangle` 是 `Rectangle` 自己的 public 成员 |
| `rect.move(3, 2);` | **编译报错** | `move` 在 `Rectangle` 中变为 private，类外不能调用 |
| `rect.getX()` | **编译报错** | `getX` 变为 private |
| `rect.getY()` | **编译报错** | `getY` 变为 private |
| `rect.getW()` | 通过 | `Rectangle` 自己的 public 成员 |
| `rect.getH()` | 通过 | 同上 |
| `Point *p = &rect;`（若添加） | **编译报错** | private 继承在类外禁止派生类到基类的隐式转换 |

`Rectangle::initRectangle` **内部**调用 `initPoint(x, y)` 仍然是合法的：private 继承只改变“类外”的访问权限，派生类自己的成员函数仍可访问基类的 public/protected 成员（它们现在是派生类的 private 成员，但在派生类内部可见）。

本机实际编译错误（完整输出见 `src/03_example71_private_compile_error/说明.md`）：

```text
main.cpp:34:19: error: 'void Point::move(float, float)' is inaccessible within this context
     rect.move(3, 2);
main.cpp:34:19: error: 'Point' is not an accessible base of 'Rectangle'
main.cpp:35:23: error: 'float Point::getX() const' is inaccessible within this context
     cout << rect.getX() << ", "
main.cpp:35:23: error: 'Point' is not an accessible base of 'Rectangle'
main.cpp:36:23: error: 'float Point::getY() const' is inaccessible within this context
          << rect.getY() << ", "
main.cpp:36:23: error: 'Point' is not an accessible base of 'Rectangle'
```

每条错误都伴随 `'Point' is not an accessible base of 'Rectangle'`，这正是 private 继承在类外不可见、不可向上转换的体现。教材中的例 7-2 正是这个私有继承版本：它把 `Point` 的接口完全藏进 `Rectangle` 内部，只暴露 `initRectangle/getW/getH`。

### ④ 设计一个含 protected 数据成员的 Shape 基类，说明其合理性

**题目**：设计一个含 `protected` 数据成员的 `Shape` 基类，并说明其合理性。

**答案**：

设计目标：所有形状都有名字和面积；外部只能读，不能随意改；派生类在构造和修改尺寸时必须能维护面积。

```cpp
class Shape {
public:
    Shape(const std::string &name, double area = 0.0);
    void print() const;                     // 输出 name 与 area
    std::string getName() const { return name; }
    double getArea() const { return area; }
protected:
    std::string name;   // 派生类构造时写入
    double area;        // 派生类按公式维护的缓存值
};

class Circle : public Shape {
public:
    explicit Circle(double radius)
        : Shape("Circle", 3.14159265358979323846 * radius * radius),
          radius(radius) {}
    void setRadius(double r) {
        radius = r;
        area = 3.14159265358979323846 * r * r;   // 直接更新基类 protected 成员
    }
private:
    double radius;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : Shape("Rectangle", w * h), width(w), height(h) {}
    void setSize(double w, double h) {
        width = w;
        height = h;
        area = w * h;
    }
private:
    double width, height;
};
```

**为什么用 protected 而不是 public/private：**

1. **不能设为 public**：`area` 是由半径/长宽推导出来的缓存值，如果外部能直接写 `c.area = 100`，就会和 `radius` 不一致，破坏对象不变式。`name` 也不应被外部随意改。
2. **不能设为 private**：派生类的 `setRadius/setSize` 需要在每次尺寸变化时同步更新 `area`；如果 `area` 是基类 private，派生类无法直接维护它，只能绕道调用基类的 public/protected setter，或者在每次修改时重新构造基类子对象，既笨拙又容易漏更新。
3. **protected 正好合适**：它对“派生类成员函数”开放，对“类外普通代码”关闭，既保证派生类能维护基类状态，又保证外部只能通过 `getArea()` 只读访问。

**合理性边界（重要）**：protected 数据成员会让派生类**依赖基类的内部表示**。本例中 `area` 是缓存，如果以后把“缓存面积”改成“每次按公式计算”，所有直接写 `area` 的派生类都要改。因此更严格的设计是：数据成员保持 private，只给派生类一个 protected 的 `setArea(double)` 或 protected 的 `updateArea()` 函数，这样基类可以随时改变存储方式而不影响派生类。另一种做法是把 `area()` 设计成虚函数（第 8 章），连缓存都不需要。教材阶段用 protected 数据成员是可以的，但要明白它换来了方便、牺牲了封装性。

**运行结果**（`src/04_shape_protected`，多文件）：

```text
Circle: area = 12.57
Circle: area = 28.27
Rectangle: area = 6.00
Rectangle: area = 20.00

through Shape*: Circle, area=28.27
Circle: area = 28.27
```

半径从 2 改为 3 后面积从 12.57 更新为 28.27；长宽从 2×3 改为 4×5 后面积从 6.00 更新为 20.00。最后通过 `Shape*` 调用 `print()`，读到的是派生类更新后的 `area`，说明 protected 成员确实由派生类维护、由基类接口读取。

## 挑战题（拓展）

### ⑤ 论证：为什么“公有继承必须表达 is-a”？违反时会发生什么？

**题目**：论证为什么公有继承必须表达 is-a，违反时会发生什么。

**答案**：

**（1）公有继承在语言层面是一份“可替换”承诺。** 公有继承后，派生类对象可以绑定到基类引用/指针，派生类对象可以初始化基类对象，基类的 public 成员在派生类对象上仍然可调用。这意味着：任何接受 `Base&`/`Base*` 的代码，都必须能够安全地接受一个 `Derived` 对象。这就是里氏替换原则（LSP）：派生类必须能在不改变程序正确性的前提下替换基类。因此公有继承的语义不是“复用了一些代码”，而是“Derived is-a Base，并遵守 Base 的契约”。

**（2）违反 is-a 时，编译器不会报错，但语义会坏。** 类型系统只检查接口是否存在，不检查行为是否一致。典型反例：

- **正方形继承长方形**：

```cpp
#include <cassert>

class Rectangle {
public:
    virtual void setWidth(int w)  { width = w; }
    virtual void setHeight(int h) { height = h; }
    int area() const { return width * height; }
protected:
    int width = 0, height = 0;
};

class Square : public Rectangle {
public:
    void setWidth(int w) override  { width = height = w; }
    void setHeight(int h) override { width = height = h; }
};

void f(Rectangle &r) {          // 只依赖 Rectangle 的契约
    r.setWidth(5);
    r.setHeight(4);
    assert(r.area() == 20);     // Rectangle 的语义：5*4=20
}
```

传入 `Square` 时，`setWidth(5)` 把宽高都设为 5，`setHeight(4)` 又把宽高都设为 4，最后面积是 16，断言失败。`Square` 在数学上是长方形，但在“可独立设置宽高”的行为契约下不是可替换的 `Rectangle`——这就是违反 is-a 的典型后果：编译通过、运行错误。

- **企鹅继承鸟**：`Bird` 有 `fly()`，`Penguin : public Bird` 只能把 `fly()` 写成空实现或抛异常；所有调用 `bird.fly()` 的代码都会得到错误行为。
- **栈继承 vector**：`class Stack : public std::vector<int>` 后，用户可以直接 `push_back`、`insert`、`operator[]`，绕过栈“后进先出”的约束，栈的不变式被破坏。

**（3）违反 is-a 的具体危害：**

1. **切片**：`Base b = derived;` 只复制基类部分，派生类的额外状态被丢掉（第 23 次作业详述）。
2. **契约破坏**：基类的前置条件/后置条件/不变式在派生类中不成立，调用方基于基类契约写的代码出现逻辑错误。
3. **静态绑定的“假多态”**：若基类函数不是虚函数，通过基类指针调用的是基类版本，派生类的“定制”根本不生效；即使改成虚函数，也只能解决分派，解决不了语义不一致。
4. **维护灾难**：基类新增/修改接口会波及所有“假 is-a”的派生类，派生类被迫实现自己语义上不支持的操作。
5. **无法用类型系统发现**：错误往往只在特定输入/断言/测试中暴露，代码评审也很难一眼看出。

**结论**：公有继承应当且只能用于表达 is-a + 可替换。若只是想复用实现（has-a / is-implemented-in-terms-of），应使用组合或私有继承，并把基类接口藏起来，避免调用方误以为存在 is-a 关系。

### ⑥ 对比私有继承与组合实现 has-a 的优缺点

**题目**：对比私有继承与组合实现 has-a 的优缺点。

**答案**：

“用 vector 实现一个栈”是经典例子：栈 has-a（或 is-implemented-in-terms-of）vector。

**私有继承版本：**

```cpp
class StackA : private std::vector<int> {
public:
    void push(int x) { push_back(x); }
    int pop() { int x = back(); pop_back(); return x; }
    bool empty() const { return vector<int>::empty(); }
    size_t size() const { return vector<int>::size(); }
};
```

**组合版本：**

```cpp
class StackB {
public:
    void push(int x) { data.push_back(x); }
    int pop() { int x = data.back(); data.pop_back(); return x; }
    bool empty() const { return data.empty(); }
    size_t size() const { return data.size(); }
private:
    std::vector<int> data;
};
```

对比：

| 维度 | 私有继承 | 组合 |
| --- | --- | --- |
| 表达的关系 | “用……实现”（implementation inheritance），外部不是 is-a | “有一个”（has-a），语义最直白 |
| 对基类 public/protected 成员的访问 | 派生类内部可以使用（public/protected 均变为 private） | 只能使用成员对象公开的接口 |
| 能否访问基类 protected 成员 | 能 | 不能 |
| 能否重写基类虚函数 | 能（若基类有虚函数） | 不能，除非自己写一层转发/包装 |
| 空基类优化（EBO） | 空基类不占空间 | 空成员对象至少占 1 字节（C++17 无 `[[no_unique_address]]`；该属性是 C++20 特性，本机 GCC 8.1 不支持，这里仅作知识补充） |
| 耦合度 | 高：依赖基类的实现细节、头文件、ABI；基类改动可能逼派生类重编译/改代码 | 低：只依赖成员对象的公开接口 |
| 接口暴露 | 基类所有 public/protected 名字进入派生类作用域（虽为 private，但会造成名字隐藏、`using` 冲突） | 只暴露自己写的接口，封装彻底 |
| 替换实现 | 困难：基类在编译期固定，换容器要改继承关系 | 容易：改成员类型，或持有接口指针/策略对象，运行时替换 |
| 多继承多个实现 | 可以继承多个基类 | 需要多个成员对象，更清晰 |
| 析构安全 | 若通过基类指针删除派生类对象，基类需要虚析构；私有继承在类外通常阻止这种删除 | 无此问题 |
| 典型适用场景 | 需要访问 protected 成员、需要重写虚函数、需要 EBO、框架要求继承 | 绝大多数 has-a 场景，默认首选 |

**本例运行结果**（`src/05_private_inherit_vs_composition`）：

```text
private inheritance: size=5, pop order: 50 40 30 20 10
composition      : size=5, pop order: 50 40 30 20 10

sizeof(StackA)=24, sizeof(StackB)=24, sizeof(vector<int>)=24

Both expose only push/pop/empty/size; vector's interface is hidden.
```

两种实现的行为完全一致，`sizeof` 也相同（vector 不是空类，EBO 在这里帮不上忙）。真正的差别在可维护性：

- `StackA` 中 `empty()` 必须写成 `vector<int>::empty()`，否则会递归调用自己；`push_back`、`back`、`pop_back` 等名字直接进入 `StackA` 的作用域，虽然外部不可访问，但内部容易与自定义名字冲突。若将来想把底层容器换成 `std::deque`，`StackA` 的继承列表和所有基类名字都要改。
- `StackB` 只需要改成员 `data` 的类型；`StackB` 的接口完全由自己控制，不会意外继承 vector 的几十个成员，也不会受 vector 的 ABI 变化影响。

**结论**：默认用组合表达 has-a；只有在确实需要“访问基类 protected 成员 / 重写基类虚函数 / 空基类优化 / 与要求继承的框架对接”时，才考虑私有继承。私有继承是一种实现技巧，不是设计关系的首选。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_access_table` | 基础题 ① | 三种继承方式下成员访问与向上转换，`static_assert` 编译期验证 |
| `src/02_protected_object_access_compile_error` | 基础题 ② | 故意编译失败：类外通过对象访问 protected 成员 |
| `src/03_example71_private_compile_error` | 进阶题 ③ | 故意编译失败：例 7-1 改为 private 继承后的报错语句 |
| `src/04_shape_protected` | 进阶题 ④ | Shape/Circle/Rectangle 多文件设计，protected 数据成员维护面积 |
| `src/05_private_inherit_vs_composition` | 挑战题 ⑥ | 私有继承与组合两种栈实现对比 |

`src/02...` 与 `src/03...` 是故意展示编译错误的目录，内含 `说明.md` 记录真实报错，**不参与正常编译**；其余 3 个程序均编译运行通过。

## 编译与运行

正常程序：

```bash
cd src/01_access_table
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

`04_shape_protected` 为多文件，同样在目录内用 `*.cpp` 一起编译。两个 `_compile_error` 目录按 README 中的命令编译会得到 `说明.md` 中记录的报错，这是题目的预期结果，不应“修好”。

本次作业的 3 个正常程序均已在 MinGW-w64 g++ 8.1.0、`-std=c++17` 下编译通过并实际运行，README 中的输出为真实运行结果；两处编译错误也是在本机实际编译得到的原文。

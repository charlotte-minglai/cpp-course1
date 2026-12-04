# 第 30 次课后作业：抽象类与纯虚函数

> 题目见 [题目.png](题目.png)。

## 基础题（必做）

### 1. 纯虚函数的声明语法

**题目**：写出纯虚函数的声明语法。

**答案**：

```cpp
class 类名 {
public:
    virtual 返回类型 函数名(参数表) [const] [noexcept] = 0;
};
```

要点：

- `= 0` 是纯虚说明符，只能出现在**类内**的虚函数声明处，不能写在类外定义上；类内声明处不写函数体，但可以在类外单独给出定义（此时类仍然是抽象的）。
- 只要一个类含有（或从基类继承而未被覆盖的）纯虚函数，这个类就是**抽象类**，不能定义对象。
- 派生类必须覆盖所有纯虚函数，才能成为具体类并定义对象；只覆盖一部分，派生类仍然是抽象类。
- 纯虚函数也可以有定义，语法是在类外写 `返回类型 类名::函数名(参数表) { ... }`。这时类仍然是抽象的，派生类可以用 `基类名::函数名(...)` 显式调用这份实现。
- 纯虚析构函数是合法且常用的写法，见挑战题 5。

例如：

```cpp
class Shape {
public:
    virtual double getArea() const = 0;   // 纯虚函数
    virtual double getPerim() const = 0;  // 纯虚函数
    virtual ~Shape() {}                   // 抽象类也应提供虚析构
};
```

### 2. 抽象类的三条注意事项

**题目**：列出抽象类的三条注意事项。

**答案**：

1. **抽象类不能实例化**。不能定义抽象类对象，不能把它按值作为函数参数或返回值，不能定义抽象类数组，也不能用 `new` 直接创建抽象类对象。但可以定义抽象类的**指针和引用**，让它们指向/绑定到实现了全部纯虚函数的具体派生类对象；这正是多态编程的常用方式。
2. **抽象类可以有构造函数，且通常需要构造函数**。派生类构造时必须先构造基类子对象，抽象基类的构造函数负责初始化基类中的数据成员。构造函数一般声明为 `protected`，防止外部直接构造；构造函数本身**不能**是虚函数，也不能是纯虚函数。抽象类的析构函数应当是 `virtual`（若可能通过基类指针 `delete`），保证派生类析构被调用。
3. **派生类必须实现全部纯虚函数才能成为具体类**。少实现一个，派生类仍然是抽象类，仍然不能定义对象；此时编译器会在实例化时报“cannot declare variable ... to be of abstract type”。另外，纯虚函数虽然可以有类外定义，但派生类仍必须覆盖它，否则不能实例化。

补充注意事项：

- 抽象类可以有普通成员函数、静态成员、数据成员，也可以被继承和继续派生。
- 抽象类不能作为联合体（union）的成员类型，不能按值参与需要完整对象的场合。
- 抽象类的纯虚函数可以是 `protected` 的，此时只能通过基类接口或派生类内部调用，外部不能直接调用。

## 进阶题（熟练）

### 3. 上机完成例 8-6，尝试定义 Base1 对象观察编译错误

**题目**：上机完成例 8-6（纯虚函数与抽象类），并尝试定义 `Base1` 对象，观察编译错误。

**答案**：例 8-6 把 `Base1::display()` 改为纯虚函数，`Base1` 成为抽象类；`Base2` 和 `Derived` 实现了 `display()`，可以定义对象。核心代码：

```cpp
class Base1 {
public:
    virtual void display() const = 0;
    virtual ~Base1() {}
};
class Base2 : public Base1 {
public:
    void display() const override { cout << "Base2::display()" << endl; }
};
class Derived : public Base2 {
public:
    void display() const override { cout << "Derived::display()" << endl; }
};
void fun(Base1 *ptr) { ptr->display(); }
```

抽象类虽然不能定义对象，但可以作为指针/引用的类型使用；`fun(&base2)`、`fun(&derived)` 通过抽象基类指针调用，仍然是动态绑定。

**运行结果**（`src/03_example8_6_abstract`）：

```text
--- 通过抽象基类指针调用 ---
Base2::display()
Derived::display()
--- 通过抽象基类引用调用 ---
Base2::display()
Derived::display()
--- 抽象基类指针数组 ---
Base2::display()
Derived::display()
```

**编译错误观察**（`src/03_abstract_instantiate_compile_error`，该目录故意不参与正常编译）：在 `main` 中写 `Base1 base1;`，GCC 8.1.0 的实际输出为：

```text
main.cpp: In function 'int main()':
main.cpp:12:11: error: cannot declare variable 'base1' to be of abstract type 'Base1'
     Base1 base1;  // 错误：cannot declare variable 'base1' to be of abstract type 'Base1'
           ^~~~~
main.cpp:5:7: note:   because the following virtual functions are pure within 'Base1':
 class Base1 {
       ^~~~~
main.cpp:7:18: note: 	'virtual void Base1::display() const'
     virtual void display() const = 0;
                  ^~~~~~~
```

原因：`Base1` 含有纯虚函数 `display()`，是抽象类，编译器不允许为它分配对象或调用构造函数；正确做法是定义 `Base1*` 或 `Base1&`，绑定到 `Base2`/`Derived` 对象。完整说明见该目录下的 [说明.md](src/03_abstract_instantiate_compile_error/说明.md)。

### 4. 设计抽象 Shape：getArea()/getPerim() 纯虚，派生 Rectangle/Circle

**题目**：设计抽象类 `Shape`，`getArea()`、`getPerim()` 为纯虚函数，派生 `Rectangle`、`Circle`，并用基类指针测试。

**答案**：本题即教材第 8 章习题 8-6；第 31 次作业进阶题 4.1 又按教材完整要求用 `new`/`delete` 实现了一版，并补充了构造/析构顺序的验证。

```cpp
class Shape {
public:
    virtual ~Shape() {}
    virtual double getArea() const = 0;
    virtual double getPerim() const = 0;
    virtual const char *name() const = 0;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    double getArea() const override { return width * height; }
    double getPerim() const override { return 2.0 * (width + height); }
    const char *name() const override { return "Rectangle"; }
private:
    double width, height;
};

class Circle : public Shape {
public:
    explicit Circle(double r) : radius(r) {}
    double getArea() const override { return kPi * radius * radius; }
    double getPerim() const override { return 2.0 * kPi * radius; }
    // ...
private:
    static const double kPi;
    double radius;
};
const double Circle::kPi = 3.14159265358979323846;
```

测试用 `vector<Shape *>` 保存两种图形的对象，统一用基类指针调用纯虚接口，累加面积和周长；最后通过 `Shape*` 逐个 `delete`，依靠虚析构函数保证 `Rectangle`/`Circle` 的析构被正确调用。`Shape` 不能定义对象，所以所有具体图形都必须由派生类提供完整实现。

**运行结果**（`src/04_shape_abstract`）：

```text
1. Rectangle：面积 = 12.0000，周长 = 14.0000
2. Circle：面积 = 12.5664，周长 = 12.5664
3. Rectangle：面积 = 3.7500，周长 = 8.0000
合计：面积 = 28.3164，周长 = 34.5664
所有对象已通过 Shape* 安全释放。
```

## 挑战题（拓展）

### 5. 思考：抽象类的构造函数/析构函数怎么写？纯虚析构函数存在吗？

**题目**：思考抽象类的构造函数、析构函数怎么写？纯虚析构函数存在吗？

**答案**：

（1）**构造函数**。抽象类可以有构造函数，而且往往必须有：派生类构造对象时，编译器先调用抽象基类的构造函数来初始化基类子对象。写法与普通类相同，但通常放在 `protected` 区，避免外部误用：

```cpp
class Shape {
public:
    virtual ~Shape() {}
    virtual double getArea() const = 0;
protected:
    Shape() = default;                 // 只允许派生类调用
    Shape(const Shape &) = default;
};
```

构造函数不能是虚函数，也不能是纯虚函数（原因见第 29 次作业挑战题 6：对象还没构造完，`vptr` 尚未建立）。如果抽象类只有纯虚接口、没有数据成员，可以不写构造函数，让编译器生成默认版本。

（2）**析构函数**。若程序可能通过基类指针 `delete` 派生类对象，基类析构函数必须是 `virtual`；否则只调用基类析构，派生类资源泄漏，属于未定义行为。若确定不会通过基类指针删除，也可以写成 `protected` 的非虚析构函数，禁止外部删除。

（3）**纯虚析构函数存在**，语法为 `virtual ~Base() = 0;`。它使 `Base` 成为抽象类，但**必须**在类外给出函数体：

```cpp
class Base {
public:
    virtual ~Base() = 0;
};
Base::~Base() { /* 必须定义 */ }
```

原因：派生类析构时，编译器会自动调用基类析构函数；即使它是纯虚的，也需要一份可执行的函数体，否则链接失败。纯虚析构函数的作用通常只是“让这个基类不能被实例化”，同时保留正常的析构链。

**运行结果**（`src/05_pure_virtual_dtor`）：

```text
--- 通过基类指针 new/delete ---
Derived::Derived()
Derived::~Derived()
Base::~Base()（纯虚析构函数的定义被执行）
--- 栈对象 ---
Derived::Derived()
Derived::~Derived()
Base::~Base()（纯虚析构函数的定义被执行）
```

可以看到：`Base` 因为有纯虚析构函数而不能定义对象，但 `Derived` 析构后仍然正确调用了 `Base::~Base()`。

### 6. 查资料：抽象类与“接口”（Java interface）的异同

**题目**：查阅资料，说明抽象类与 Java 接口（interface）的异同。

**答案**：

相同点：

- 两者都用于定义“协议/契约”，都不能被直接实例化，都要由具体类型实现其抽象操作。
- 都可以利用多态：用抽象类或接口类型的引用指向具体实现对象，调用时动态分派。
- 都能被继承/实现，并强制子类型提供指定的方法。

不同点：

| 维度 | C++ 抽象类 | Java interface |
| --- | --- | --- |
| 数据成员 | 可以有实例数据成员、静态成员、常量 | 字段隐式为 `public static final` 常量；Java 8 前没有实例状态 |
| 方法 | 可以有抽象方法、普通方法、构造器、`protected/private` 方法 | 方法隐式 `public abstract`；Java 8 起可有 `default`/`static` 方法，Java 9 起可有 `private` 方法；不能有构造器 |
| 继承 | 类只能单继承一个基类，但可以继承多个接口（C++ 多继承） | 类只能单继承一个类，但可实现多个接口；接口可多继承接口 |
| 构造/析构 | 抽象类有构造函数（供派生类调用）和析构函数 | 接口没有构造器，也没有析构概念 |
| 语义 | “is-a”：表示同类事物的通用抽象，可带共享状态和实现 | “can-do”：表示一种能力/角色，强调可插拔的契约 |
| 状态 | 可有成员变量保存对象状态 | 不能保存实例状态（常量除外） |

C++ 没有 `interface` 关键字。通常用“只含纯虚函数（和一个虚析构函数）、没有数据成员”的抽象类来模拟接口：

```cpp
class Drawable {
public:
    virtual ~Drawable() = default;
    virtual void draw() const = 0;
};
```

C++ 的类可以多继承多个这样的“纯接口”，效果类似 Java 的 `implements A, B`；但要注意菱形继承带来的二义性，必要时使用虚继承。与 Java 接口相比，C++ 抽象类更灵活：它既可以当“纯接口”，也可以带数据成员和公共实现，因而同时覆盖了 Java 抽象类和接口的部分职责。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/03_example8_6_abstract` | 进阶题 3 | 例 8-6：纯虚函数与抽象基类指针/引用调用 |
| `src/03_abstract_instantiate_compile_error` | 进阶题 3 | 故意实例化抽象类，附 `说明.md` 记录实际编译错误，不参与正常编译 |
| `src/04_shape_abstract` | 进阶题 4 | 抽象 Shape + Rectangle/Circle，纯虚面积/周长接口 |
| `src/05_pure_virtual_dtor` | 挑战题 5 | 纯虚析构函数的定义与调用顺序验证 |

## 编译与运行说明

正常目录的编译方式：

```bash
cd src/03_example8_6_abstract
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

`src/03_abstract_instantiate_compile_error` 故意编译失败，不要放入统一编译；其实际错误已记录在目录内的 `说明.md`。本机为 MinGW-w64 GCC 8.1.0（C++17），源码 UTF-8 保存，`-fexec-charset=GBK` 用于 Windows 控制台中文显示；README 中的输出均为实际运行结果（按 UTF-8 转码记录）。

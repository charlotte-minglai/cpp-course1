# 第 21 次课后作业：继承与派生基础

> 题目见 [题目.png](题目.png)。

本次作业围绕“继承与派生”的基本概念展开：先弄清继承与派生的关系、单继承/多继承的语法和派生类的生成步骤，再用 Card 类层次练习继承设计，最后讨论名字隐藏与开闭原则。

## 基础题（必做）

### ① 用一句话说清继承与派生的关系

**题目**：用一句话说清继承与派生的关系。

**答案**：继承和派生是同一个机制的两个视角——基类（父类）把已有成员“遗传”给新类，这叫继承；在已有类的基础上定义新类、并增加或改造成员，这叫派生。派生类对象在内存中包含一个完整的基类子对象，因此“派生类 is-a 基类”，基类的公有接口对派生类对象仍然可用。

更具体地说：

- **继承**强调“复用”：派生类自动获得基类除构造函数、析构函数之外的全部数据成员和成员函数。
- **派生**强调“扩展”：派生类可以新增成员，也可以对基类同名成员进行隐藏（后续章节还会学习虚函数意义上的覆盖）。
- 语法上写作 `class 派生类 : 继承方式 基类`，箭头从派生类指向基类，表示“派生自”。

### ② 写出单继承和多继承的定义语法各一例

**题目**：写出单继承和多继承的定义语法各一例。

**答案**：

单继承——一个派生类只有一个直接基类：

```cpp
class Person {
public:
    Person(const std::string &n, int a) : name(n), age(a) {}
    void showPerson() const;
protected:
    std::string name;
    int age;
};

class Student : public Person {          // 单继承
public:
    Student(const std::string &n, int a, const std::string &i)
        : Person(n, a), id(i) {}         // 派生类构造函数调用基类构造函数
private:
    std::string id;
};
```

多继承——一个派生类有多个直接基类，基类之间用逗号分隔：

```cpp
class Teacher { /* ... */ };
class Researcher { /* ... */ };

class TeacherResearcher : public Teacher, public Researcher {   // 多继承
public:
    TeacherResearcher(const std::string &t, const std::string &d,
                      const std::string &f, const std::string &p)
        : Teacher(t, d), Researcher(f), project(p) {}
private:
    std::string project;
};
```

语法要点：

1. 每个基类前面的 `public/protected/private` 只作用于**紧跟其后的那一个基类**，不是“一改全改”。
2. `class` 的默认继承方式是 `private`，`struct` 的默认继承方式是 `public`；实际工程中应显式写出继承方式。
3. 派生类构造函数通过**初始化列表**把参数传给直接基类的构造函数；基类构造顺序按**基类声明顺序**，与初始化列表书写顺序无关。
4. 多继承时，若多个基类有同名成员，直接使用会产生二义性，需要用作用域分辨符 `d.Base1::fun()` 或虚基类解决（第 24 次作业详述）。

**运行结果**（`src/01_inherit_syntax`）：

```text
=== single inheritance ===
Person  : Zhang San, age 20
Student : Zhang San, age 20, id 2025302183225

=== multiple inheritance ===
Teacher : Associate Professor, dept Computer Science
Researcher: field Animal Re-ID
Project : Cross-species Retrieval

sizeof(Student)=72, sizeof(TeacherResearcher)=128
```

`sizeof(Student)=72` 说明派生类对象中确实包含基类的数据成员（`std::string` 在 64 位 MinGW 下占 32 字节，`Student` 为 `string name + int age + string id`，再考虑对齐）；`TeacherResearcher` 同时包含 `Teacher` 和 `Researcher` 两个基类子对象，因此更大。

### ③ 派生类生成过程的三步是什么？

**题目**：派生类生成过程的三步是什么？

**答案**：教材把派生类的生成概括为三步：

1. **吸收基类成员**：派生类把基类中除构造函数、析构函数之外的全部成员（数据成员和成员函数）吸收进来，成为自己的一部分。派生类对象中因此包含一个完整的基类子对象；基类的 `private` 成员也被吸收进对象布局，只是派生类的成员函数不能直接访问它们。
2. **改造基类成员**：包括两方面——一是继承方式带来的**访问控制改造**（例如私有继承会把基类公有成员在派生类中变成私有，见第 22 次作业）；二是在派生类中定义与基类**同名**的成员，从而**隐藏**基类的同名成员（不是重载，因为作用域不同）。
3. **新增派生类成员**：派生类可以增加新的数据成员和成员函数，形成自己的接口，这是派生类扩展功能的直接体现。

这三步不是三个独立的编译阶段，而是理解派生类对象构成的一种划分：派生类对象 = 基类子对象（吸收）+ 对基类名字的重新声明（改造）+ 派生类新增成员。

**运行结果**（`src/02_derived_three_steps`）：

```text
sizeof(Base)=4, sizeof(Derived)=8
Base ctor   , x=1
Derived ctor, y=2
Derived::show, x=1, y=2
Base::show   , x=1
Derived::extra, x+y=3
getX() from Base = 1
--- leaving main ---
Derived dtor
Base dtor
```

对应关系：

- `sizeof(Derived)=8`：4 字节来自吸收的 `Base::x`，4 字节来自新增的 `Derived::y`。
- `d.show()` 调用派生类改造后的版本；`d.Base::show()` 显式访问被隐藏的基类版本。
- `d.extra()` 是第三步新增的成员函数。
- 构造顺序“先基类、后派生类”，析构顺序相反，说明基类子对象是派生类对象不可分割的一部分。

## 进阶题（熟练）

### ④ 设计 Card 基类 + StudentCard / StaffCard 派生类（UML 图 + 代码框架）

**题目**：设计 Card 基类与 StudentCard、StaffCard 派生类，给出 UML 图和代码框架。

**答案**：

UML 类图（`-` 私有，`#` 保护，`+` 公有）：

```mermaid
classDiagram
    class Card {
        -string cardNo
        -string owner
        -double balance
        +Card(no, owner, balance)
        +show() void
        +consume(amount) bool
        +recharge(amount) void
        +getNo() string
        +getOwner() string
        +getBalance() double
    }
    class StudentCard {
        -string school
        -double discount
        +StudentCard(no, owner, balance, school, discount)
        +show() void
        +pay(amount) bool
        +setDiscount(d) void
    }
    class StaffCard {
        -string department
        -double subsidy
        +StaffCard(no, owner, balance, department, subsidy)
        +show() void
        +grantSubsidy() void
    }
    Card <|-- StudentCard
    Card <|-- StaffCard
```

对应的文字关系：`StudentCard --|> Card`、`StaffCard --|> Card`，两者都是公有继承，表示“学生卡是一种卡”“教工卡是一种卡”。

设计说明：

- `Card` 持有所有卡共有的属性 `cardNo/owner/balance`，并提供 `consume()`（消费）与 `recharge()`（充值）；余额放在 `protected`，派生类可以直接读写以完成折扣、补贴等业务。
- `StudentCard` 新增 `school` 和 `discount`，`pay(amount)` 按折扣计算实际扣款，内部复用基类 `consume()`，避免重复实现余额校验。
- `StaffCard` 新增 `department` 和 `subsidy`，`grantSubsidy()` 复用基类 `recharge()` 发放补贴。
- 两个派生类都重新定义了 `show()`，在基类信息后追加自己的字段；这是对基类同名成员的**隐藏**。若通过 `Card&` 调用 `show()`，由于本章的 `show()` 不是虚函数，仍然调用 `Card::show()`（静态绑定），这一点在第 23、27 次作业会继续讨论。

代码框架（完整可编译版本见 `src/03_card_hierarchy`，采用多文件）：

```cpp
// Card.h
class Card {
public:
    Card(const std::string &no, const std::string &owner, double balance = 0.0);
    void show() const;
    bool consume(double amount);
    void recharge(double amount);
    // getters ...
protected:
    std::string cardNo;
    std::string owner;
    double balance;
};

// StudentCard.h
class StudentCard : public Card {
public:
    StudentCard(const std::string &no, const std::string &owner, double balance,
                const std::string &school, double discount);
    void show() const;
    bool pay(double amount);
private:
    std::string school;
    double discount;
};

// StaffCard.h
class StaffCard : public Card {
public:
    StaffCard(const std::string &no, const std::string &owner, double balance,
              const std::string &department, double subsidy);
    void show() const;
    void grantSubsidy();
private:
    std::string department;
    double subsidy;
};
```

**运行结果**（`src/03_card_hierarchy`，多文件一起编译）：

```text
[StudentCard] no=S2025001, owner=Li Ming, balance=100, school=Wuhan University, discount=0.8
pay 30.00 (20% off) -> ok
[StudentCard] no=S2025001, owner=Li Ming, balance=76, school=Wuhan University, discount=0.8
[StaffCard] no=T1001, owner=Wang Fang, balance=200, department=Computer Science, subsidy=1500
consume 800.00 -> ok
[StaffCard] no=T1001, owner=Wang Fang, balance=900, department=Computer Science, subsidy=1500

through Card& : [Card] no=S2025001, owner=Li Ming, balance=76
```

结果说明：学生卡消费 30 元按八折实际扣 24 元，余额从 100 变为 76；教工卡先发放 1500 元补贴，再消费 800 元，余额从 200 变为 900。最后一行通过 `Card&` 调用 `show()` 输出的是基类版本，直观展示了非虚函数的静态绑定。

### ⑤ 说明“隐藏”与“重载”的区别，各举一例

**题目**：说明“隐藏”（hiding）与“重载”（overload）的区别，并各举一例。

**答案**：

| 比较项 | 重载（overload） | 隐藏（hide / name hiding） |
| --- | --- | --- |
| 发生位置 | **同一个作用域**（同一个类中，或同一命名空间中的一组函数） | **不同作用域**：派生类作用域与基类作用域，或内层块与外层块 |
| 函数名 | 相同 | 相同 |
| 参数列表 | 必须不同（个数、类型、顺序至少一项不同） | 可以相同也可以不同；只要派生类声明了同名函数，基类**所有**同名函数都被隐藏 |
| 返回类型 | 不参与重载决议，仅返回类型不同不构成重载 | 不参与判断 |
| 调用方式 | 编译器按实参进行重载决议 | 默认调用派生类版本；要调用基类版本必须写 `d.Base::f(...)`，或在派生类中写 `using Base::f;` 把基类名字引入派生作用域 |

**重载的例子**（同一作用域 `print`）：

```cpp
void print(int x)         { std::cout << "int: " << x << '\n'; }
void print(double x)      { std::cout << "double: " << x << '\n'; }
void print(const char *s) { std::cout << "string: " << s << '\n'; }

print(10);      // 选 print(int)
print(3.14);    // 选 print(double)
print("hello"); // 选 print(const char*)
```

**隐藏的例子**（派生类作用域隐藏基类同名函数）：

```cpp
class Base {
public:
    void f()              { std::cout << "Base::f()\n"; }
    void f(int x)         { std::cout << "Base::f(int)\n"; }
    void f(const char *s) { std::cout << "Base::f(const char*)\n"; }
};

class Derived : public Base {
public:
    void f(double x) { std::cout << "Derived::f(double)\n"; }
};

Derived d;
d.f(3.14);      // Derived::f(double)
d.f(10);        // int 转 double，仍是 Derived::f(double)；Base::f(int) 已被隐藏
d.Base::f();    // 显式调用被隐藏的基类版本
d.Base::f(10);
```

关键点：`Derived::f(double)` 与 `Base::f(int)` **不构成重载**，因为二者不在同一作用域。派生类中一旦出现名为 `f` 的声明，基类中所有名为 `f` 的成员在**非限定查找**中都不可见。若希望基类版本重新参与重载，可在派生类中写：

```cpp
class Derived : public Base {
public:
    using Base::f;              // 把 Base::f 的全部重载引入派生作用域
    void f(double x) { /* ... */ }
};
```

此时 `d.f(10)` 会选择 `Base::f(int)`，`d.f(3.14)` 仍选择 `Derived::f(double)`。

本机实测：若直接写 `d.f();`，由于 `Base::f()` 被隐藏，编译报错：

```text
error: no matching function for call to 'Derived::f()'
note: candidate: 'void Derived::f(double)'
note:   candidate expects 1 argument, 0 provided
```

**运行结果**（`src/04_hiding_vs_overload`）：

```text
=== overload: same scope ===
print(int)         : 10
print(double)      : 3.14
print(const char*) : hello

=== hiding: derived scope hides all Base::f ===
Derived::f(double) : 3.14
Derived::f(double) : 10

=== explicitly qualify to reach hidden base versions ===
Base::f()
Base::f(int) : 10
Base::f(const char*) : hi

If Derived wrote 'using Base::f;', all Base::f overloads
would re-enter the derived scope and overload with f(double).
```

注意 `d.f(10)` 输出 `Derived::f(double) : 10`，说明实参 `int` 被隐式转换成 `double`，而不是去调用被隐藏的 `Base::f(int)`——这是隐藏最容易被忽视的坑。

## 挑战题（拓展）

### ⑥ 分析 Operation 基类层次如何支持“新增运算符不改旧代码”

**题目**：分析 Operation 基类层次如何支持“新增运算符不改旧代码”。

**答案**：

核心思想是**面向抽象编程 + 开闭原则（Open-Closed Principle）**：对扩展开放，对修改关闭。把“运算符”抽象成 `Operation` 基类，每个具体运算符是一个派生类，客户端只通过基类指针/引用调用统一的 `apply()` 接口。

设计结构：

```cpp
class Operation {
public:
    virtual ~Operation() = default;
    virtual char symbol() const = 0;
    virtual const char *name() const = 0;
    virtual double apply(double a, double b) const = 0;
};

class Add : public Operation { /* a + b */ };
class Sub : public Operation { /* a - b */ };
class Mul : public Operation { /* a * b */ };
class Div : public Operation { /* a / b */ };
```

客户端代码：

```cpp
void runAll(const std::vector<std::unique_ptr<Operation>> &ops,
            double a, double b) {
    for (const auto &op : ops) {
        std::cout << a << " " << op->symbol() << " " << b
                  << " = " << op->apply(a, b) << '\n';
    }
}
```

新增一个幂运算符时，只需**增加一个类**并在装配处把它放进容器：

```cpp
class Pow : public Operation {
public:
    char symbol() const override { return '^'; }
    const char *name() const override { return "pow"; }
    double apply(double a, double b) const override { return std::pow(a, b); }
};

ops.emplace_back(new Pow);
```

`Add/Sub/Mul/Div` 和 `runAll()` 一行都不用改。客户端不写 `switch(op)`，也不关心具体类型，只调用虚函数 `apply()`，由动态绑定选择正确实现。这正是“新增运算符不改旧代码”的机制。

需要诚实说明两个边界：

1. **本章还没讲虚函数**，上面的 `virtual/override` 是第 8 章的内容。这里先用它演示开闭原则；若不用虚函数，客户端就只能写 `switch` 或 `if/else` 判断具体类型，每加一个运算符都要改这个分支，必然违反开闭原则。
2. **“完全不改代码”是理想化说法**。新增运算符至少要在某个装配点（`main`、工厂函数或注册表）登记一次。工程上通常用“工厂 + 注册表”把这一处集中起来：新运算符类可以在自己的源文件中自注册，客户端和已有运算符类保持不变。若工厂里写 `switch`，则工厂本身需要修改，但它只是唯一的扩展点，旧运算符的实现仍然零修改。

**运行结果**（`src/05_operation_hierarchy`）：

```text
=== before extension ===
12 + 4 = 16    (add)
12 - 4 = 8    (sub)
12 * 4 = 48    (mul)
12 / 4 = 3    (div)

=== after adding Pow (old classes and runAll untouched) ===
2 + 10 = 12    (add)
2 - 10 = -8    (sub)
2 * 10 = 20    (mul)
2 / 10 = 0.2    (div)
2 ^ 10 = 1024    (pow)
```

第一次运行时容器里只有四则运算；把 `Pow` 加入容器后，同一个 `runAll()` 自动支持了 `^`，输出中新增了 `2 ^ 10 = 1024`，而前面四个类的源码没有改动。

### ⑦ 思考：武大 AI 学院课程体系中的“基础课 → 方向课”是否是一种继承层次？

**题目**：思考武大 AI 学院课程体系中“基础课 → 方向课”是否是一种继承层次。

**答案**：要分两种含义讨论，不能一概而论。

**（1）如果把它理解为“课程分类”，可以建模成继承层次。** “人工智能导论”“机器学习”是课程，“计算机视觉”“自然语言处理”也是课程；后者是前者的“一种”，符合 is-a。此时可以写：

```cpp
class Course { /* 课程号、学分、考核方式 */ };
class FoundationCourse : public Course { /* 基础课特有属性 */ };
class DirectionCourse : public Course { /* 方向课特有属性 */ };
```

方向课对象可以当作课程对象使用（放进课程表、计算总学分），公有继承的类型兼容规则成立。

**（2）如果把它理解为“基础课 → 方向课”的先后与支撑关系，则不是继承。** 课程体系图里的箭头通常表示“先修/知识支撑”：学完“高等数学”“线性代数”才能学“机器学习”，学完“机器学习”才能学“计算机视觉”。这里的“→”是**依赖/先修关系**，不是“是一种”（is-a）：

- “计算机视觉”不是“机器学习”的一种，它只是**用到**机器学习的方法；说 `class CV : public ML` 在语义上是错的。
- 方向课并不继承基础课的数据与行为，也不能替换基础课出现在“基础课”的位置上；二者是并列的课程实体，关系应建模为 `prerequisite`（先修边）或关联，而不是派生。
- 若强行用继承表达“先修”，会出现典型的继承误用：方向课被迫携带基础课的全部接口，基础课的修改会波及方向课，且无法表达“一门方向课有多门前修课”（多继承会带来菱形与语义混乱）。

**结论**：课程**分类**（基础课/方向课都是课程）可以用继承表达；课程**先后/支撑**关系不是继承，而是依赖或先修关系。判断标准仍是 is-a 与可替换性：方向课能替换课程基类，但不能替换基础课。课程体系图应当把“分类”画成继承（或分类树），把“先修”画成带箭头的前驱关系，两者不要混为一谈。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_inherit_syntax` | 基础题 ② | 单继承 Person→Student、多继承 Teacher+Researcher→TeacherResearcher |
| `src/02_derived_three_steps` | 基础题 ③ | 吸收、改造（隐藏）、新增三步；构造/析构顺序 |
| `src/03_card_hierarchy` | 进阶题 ④ | Card/StudentCard/StaffCard 多文件实现，UML 对应代码 |
| `src/04_hiding_vs_overload` | 进阶题 ⑤ | 同作用域重载 vs 跨作用域隐藏，`using Base::f` 说明 |
| `src/05_operation_hierarchy` | 挑战题 ⑥ | Operation 基类 + 四则运算 + 新增 Pow，演示开闭原则 |

## 编译与运行

在每个 `src/<目录>` 下执行：

```bash
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

本次作业的 5 个程序均已在 MinGW-w64 g++ 8.1.0、`-std=c++17` 下编译通过并实际运行，README 中的输出为真实运行结果。`-fexec-charset=GBK` 用于让 Windows 控制台正确显示源码中的中文字符串；本作业程序输出以英文和数字为主，避免终端编码干扰。

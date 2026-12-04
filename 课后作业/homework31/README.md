# 第 31 次课后作业：RTTI 与 dynamic_cast

> 题目见 [题目.png](题目.png)。

## 基础题（必做）

### 1. 多态类型与非多态类型的定义与两点差异

**题目**：说出多态类型与非多态类型的定义与两点差异。

**答案**：

**定义**：

- **多态类型（polymorphic type）**：至少声明或继承了一个虚函数的类类型。多态类型的对象在运行期带有类型信息，编译器为它生成 `vptr` 和 `vtable`，可以通过基类指针/引用进行动态绑定，也支持 `typeid` 取动态类型、`dynamic_cast` 做安全的向下/交叉转换。
- **非多态类型（non-polymorphic type）**：没有虚函数的类类型（包括内置类型、没有虚函数的类、以及只含普通成员函数的类）。它没有 `vptr`/`vtable`，函数调用在编译期静态绑定，运行期没有额外的类型信息。

**两点主要差异**：

1. **对象布局与调用方式不同**。多态类型对象通常多一个 `vptr`（64 位下多 8 字节），虚函数调用需要通过 `vptr` 查 `vtable` 间接调用，发生动态绑定；非多态类型对象没有这个指针，函数调用在编译期就确定地址，是静态绑定。例如同样的空类，无虚函数时 `sizeof` 为 1，有虚函数时 `sizeof` 为 8（见第 29 次作业的实测）。
2. **是否支持 RTTI 不同**。对多态类型的指针/引用，`typeid(*p)` 能在运行期得到对象的**动态类型**，`dynamic_cast` 能根据运行期类型做安全的向下转型或交叉转型；对非多态类型，`typeid` 只能给出**静态类型**（编译器甚至不对表达式求值），`dynamic_cast` 的向下转换会直接编译失败（源类型不是多态类型）。

补充：多态类型是实现运行时多态和 RTTI 的前提；如果不需要运行期类型识别，可以把类设计成非多态类型，减少一个指针的开销。RTTI 可以通过编译选项 `-fno-rtti` 关闭，但关闭后对多态类型使用 `dynamic_cast`、`typeid` 将无法通过编译。

### 2. dynamic_cast 指针形式的语法与失败行为

**题目**：写出 `dynamic_cast` 指针形式的语法与失败行为。

**答案**：

语法：

```cpp
目标类型 *p = dynamic_cast<目标类型 *>(源指针表达式);
```

例如：

```cpp
Base *pb = new Derived;
Derived *pd = dynamic_cast<Derived *>(pb);  // 安全向下转型
if (pd != nullptr) {
    pd->derivedOnly();
} else {
    // 实际对象不是 Derived（或不是其派生类）
}
```

要点与失败行为：

- `dynamic_cast<T*>(expr)` 的源 `expr` 必须是指针，目标 `T*` 必须是指针类型（`T` 可以是 `void`）；向下转型或交叉转型时，源类型必须是**多态类型**（含虚函数），否则编译错误。
- **成功**：返回指向目标子对象的指针。多继承下编译器会在运行期调整地址，使指针指向正确的子对象；向上转型（派生类指针 → 基类指针）总是成功。
- **失败**：返回 **`nullptr`**，**不抛异常**。如果源指针本身就是空指针，结果也是空指针。
- 与引用形式的区别：`dynamic_cast<T&>(expr)` 失败时没有“空引用”可返回，会抛出 `std::bad_cast`，见挑战题 6。
- `dynamic_cast` 不能去掉 `const`/`volatile` 限定；需要去常量性时要配合 `const_cast`。
- 运行期检查有开销；如果已经确定类型关系，用 `static_cast` 更快，但没有运行期安全检查。

## 进阶题（熟练）

### 3. 上机完成例 8-9 / 8-10，验证 typeid(*b) 的动态类型输出

**题目**：上机完成例 8-9、例 8-10，验证 `typeid(*b)` 的动态类型输出。

**答案**：例 8-9 用 `typeid` 观察基类指针所指对象的动态类型，例 8-10 用 `dynamic_cast` 判断能否安全向下转型。核心代码：

```cpp
class Base {
public:
    virtual ~Base() {}
};
class Derived1 : public Base { public: void f() const; };
class Derived2 : public Base { public: void g() const; };

void showType(const char *label, Base *p) {
    cout << typeid(*p).name() << endl;   // 动态类型
    cout << typeid(p).name() << endl;    // 指针本身的静态类型 Base*
}

void process(Base *p) {
    if (Derived1 *d1 = dynamic_cast<Derived1 *>(p)) d1->f();
    else if (Derived2 *d2 = dynamic_cast<Derived2 *>(p)) d2->g();
    else cout << "转换失败" << endl;
}
```

`typeid(*p)` 的规则是：当 `*p` 是多态类型的泛左值时，在运行期读取 `vptr` 指向的 `vtable` 中的 `type_info`，得到**动态类型**；而 `typeid(p)` 作用于指针本身，指针的静态类型是 `Base*`，所以永远输出 `Base*`。

**关于 GCC 的 `name()` 输出**：GCC 返回的是经过名称修饰（name mangling）的字符串，例如 `8Derived1`、`P4Base`，**不是**可读的 `Derived1`/`Base*`，更不会输出中文类名。本程序在打印原始修饰名的同时，用 GCC 扩展 `abi::__cxa_demangle` 解码对照；MSVC 下 `name()` 通常直接返回可读名字。不同编译器的 `name()` 内容不保证一致，不能把它当作稳定的类型标识来比较，比较类型应使用 `typeid(a) == typeid(b)`。

**运行结果**（`src/03_typeid_dynamic`）：

```text
=== 例 8-9：typeid 与动态类型 ===
Base 对象:
  typeid(*p).name() = 4Base  （解码后：Base）
  typeid(p).name()  = P4Base  （解码后：Base*）
Derived1 对象（用 Base* 指向）:
  typeid(*p).name() = 8Derived1  （解码后：Derived1）
  typeid(p).name()  = P4Base  （解码后：Base*）
Derived2 对象（用 Base* 指向）:
  typeid(*p).name() = 8Derived2  （解码后：Derived2）
  typeid(p).name()  = P4Base  （解码后：Base*）

类型比较：
  typeid(*p) == typeid(Derived1) ? true
  typeid(*p) == typeid(Derived2) ? false
  typeid(*p) == typeid(Base)     ? false

=== 例 8-10：dynamic_cast 指针形式 ===
dynamic_cast<Derived1*> 成功
  调用 Derived1 特有的 f()
dynamic_cast<Derived2*> 成功
  调用 Derived2 特有的 g()
dynamic_cast 失败，返回 nullptr（对象不是 Derived1/Derived2）

=== 向上转型与 void* 转换 ===
向上转型后 tag() = Derived1
dynamic_cast<void*>(up) 与 &d1 相同？true

=== 对照：非多态类型没有动态类型信息 ===
  typeid(*np).name() = 5NBase（解码后：NBase）
  typeid(nd).name()  = 8NDerived（解码后：NDerived）
  说明：NBase 没有虚函数，typeid(*np) 不求值，只按静态类型 NBase 给出结果。
```

结果说明：

- 同样是 `Base*` 指针，`typeid(*p)` 分别给出 `Base`、`Derived1`、`Derived2`，与 `dynamic_cast` 的成功/失败结果完全一致，二者都验证了动态类型。
- `typeid(p)` 始终是 `Base*`，说明 `typeid` 作用于指针本身时只看静态类型。
- 非多态类型 `NBase` 的指针 `np` 实际指向 `NDerived`，但 `typeid(*np)` 仍只给出 `NBase`：没有 `vptr`，运行期无从知道动态类型。这个例子从反面说明“RTTI 只对多态类型有效”。
- `dynamic_cast<void*>(up)` 返回最派生对象的地址，与 `&d1` 相同，可用于在多继承下取得完整对象起始地址。

注意：对空指针解引用后再做 `typeid(*p)` 会抛出 `std::bad_typeid`；`typeid(p)` 对空指针是安全的。RTTI 默认开启，若用 `-fno-rtti` 编译，`typeid`/`dynamic_cast` 对多态类型的使用会被拒绝。

### 4. 完成 8-6、8-7 作业

**题目**：完成教材第 8 章习题 8-6、8-7。

#### 4.1 习题 8-6：抽象类 Shape 的面积与周长

**答案**：习题 8-6 要求设计抽象类 `Shape`，把 `getArea()`、`getPerim()` 声明为纯虚函数，派生 `Rectangle` 和 `Circle`，并通过 `Shape*` 测试多态调用。第 30 次作业第 4 题已经按同一题意用 `vector<Shape*>` 实现过一版；这里按教材习题 8-6 的完整要求再实现一版，改用 `new`/`delete` 逐个对象测试，并打印构造/析构顺序，重点验证“抽象类指针 + 虚析构”的释放安全性。

核心代码：

```cpp
class Shape {
public:
    Shape() { cout << "  Shape 构造" << endl; }
    virtual ~Shape() { cout << "  Shape 析构" << endl; }
    virtual double getArea() const = 0;   // 纯虚
    virtual double getPerim() const = 0;  // 纯虚
    virtual const char *name() const = 0;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    ~Rectangle() override { cout << "  Rectangle 析构" << endl; }
    double getArea() const override { return width * height; }
    double getPerim() const override { return 2.0 * (width + height); }
    // ...
};

class Circle : public Shape {
public:
    explicit Circle(double r) : radius(r) {}
    ~Circle() override { cout << "  Circle 析构" << endl; }
    double getArea() const override { return kPi * radius * radius; }
    double getPerim() const override { return 2.0 * kPi * radius; }
    // ...
};
```

说明：

- `Shape` 含纯虚函数，不能定义对象；`Shape*` 可以指向 `Rectangle`/`Circle`，面积和周长的调用按动态类型分派。
- 基类析构函数声明为 `virtual`：`delete p` 时先执行 `Circle::~Circle`（或 `Rectangle::~Rectangle`），再执行 `Shape::~Shape`；如果析构函数不是虚函数，通过 `Shape*` 删除时只会执行 `Shape::~Shape`，派生类资源会泄漏，属于未定义行为。
- `Circle` 使用 `kPi = 3.14159265358979323846`，周长按 `2πr` 计算（教材示例里有时用 3.14 近似，本题用更精确的值）。
- 这里没有使用 RTTI；8-6 本身是抽象类/纯虚函数题，RTTI 的验证放在进阶题 3 和挑战题 6。

**运行结果**（`src/04_exercise8_6`）：

```text
--- Circle(5) ---
  Shape 构造
  Circle 构造
Circle：面积 = 78.5398，周长 = 31.4159
  Circle 析构
  Shape 析构
--- Rectangle(4, 6) ---
  Shape 构造
  Rectangle 构造
Rectangle：面积 = 24.0000，周长 = 20.0000
  Rectangle 析构
  Shape 析构
--- 通过基类指针统一调用，行为由动态类型决定 ---
```

#### 4.2 习题 8-7：公司雇员工资管理（虚基类 + 同名覆盖 + 运行时多态）

**答案**：习题 8-7 要求以 `employee` 为虚基类，派生 `manager`（经理）、`technician`（技术人员）、`salesman`（销售员），再派生出“既是经理又是技术人员”的 `developermanager` 和“既是经理又是销售员”的 `salesmanager`，用虚函数 `pay()` 计算工资。

类层次与工资规则：

```text
              employee（虚基类）
             /       |        |
       manager   technician  salesman
          |          |          |
   developermanager        salesmanager
```

- `employee`：姓名、职工号、工资级别；基本工资按级别表和当月 23 个工作日折算，请假按天扣减；普通员工 `pay() = 基本工资 × 1.5`。
- `manager`：业绩工资 = 固定奖金额 × 业绩系数；`pay() = 基本工资 + 业绩工资`。
- `technician`：业绩工资 = 每小时附加酬金 × 当月工作时数 × 研究完成进度系数。
- `salesman`：业绩工资 = 当月销售额 × 酬金提取百分比。
- `developermanager`：同时继承 `manager` 和 `technician`，业绩工资取两者业绩工资之和的一半，基本工资只算一次。
- `salesmanager`：同时继承 `manager` 和 `salesman`，业绩工资 = 经理固定奖金额的一半 + 部门总销售额 × 提成比例。

关键实现：

```cpp
class Employee {                       // 虚基类
public:
    virtual double pay(int leaveDays) const { return baseSalary(leaveDays) * 1.5; }
    virtual ~Employee() {}
protected:
    double baseSalary(int leaveDays) const { /* 级别表 × (23 - 请假天数) / 23 */ }
};

class Manager : virtual public Employee { /* pay() 覆盖 */ };
class Technician : virtual public Employee { /* pay() 覆盖 */ };
class Salesman : virtual public Employee { /* pay() 覆盖 */ };

class DeveloperManager : public Manager, public Technician {
public:
    double pay(int leaveDays) const override {
        double m = Manager::prize * Manager::factor;
        double t = Technician::hourlyBonus * Technician::hours * Technician::progress;
        return Employee::baseSalary(leaveDays) + (m + t) / 2.0;
    }
};
```

要点：

1. **虚基类**：`manager`、`technician`、`salesman` 都 `virtual public Employee`，这样 `developermanager`/`salesmanager` 多重继承时只保留一份 `Employee` 子对象，避免菱形继承的二义性和重复数据。最派生类的构造函数负责初始化虚基类 `Employee`，中间类的 `Employee(...)` 初始化会被忽略。
2. **同名覆盖**：每个派生类都重新定义 `pay()`，签名与基类一致，构成 override；直接对象调用 `m.pay(2)` 在编译期选中 `Manager::pay`，通过 `Employee&` 调用 `e.pay(2)` 则在运行期分派到 `Manager::pay`，两者结果相同但绑定时机不同。
3. **运行时多态**：`vector<Employee*>` 统一保存六种员工对象，循环中 `staff[i]->pay(leaveDays)` 按动态类型计算工资；`Employee` 的虚析构保证 `delete staff[i]` 能正确释放派生类对象。
4. **输入处理**：原题要求输入请假天数，本程序固定 `leaveDays = 2`，避免交互，保证结果可复现；修改 `main` 中的常量即可测试其它天数。

**运行结果**（`src/04_exercise8_7`）：

```text
=== 运行时多态：统一按 Employee* 计算，请假 2 天 ===
1001  张三  普通员工  工资 = 1369.57
1002  李四  经理  工资 = 4226.09
1003  王五  技术人员  工资 = 6678.26
1004  赵六  销售员  工资 = 3084.78
1005  孙七  开发部经理  工资 = 5781.52
1006  周八  销售部经理  工资 = 5826.09
工资总额 = 26966.30

=== 同名覆盖 vs 运行时多态 ===
直接对象调用 m.pay(2)      = 4226.09（编译期选中 Manager::pay）
基类引用调用 e.pay(2)      = 4226.09（运行期分派到 Manager::pay）
普通员工对象 pay(2)        = 2739.13（Employee::pay）
```

## 挑战题（拓展）

### 5. 思考：为什么 RTTI 只对多态类型适用？（从 vptr 角度）

**题目**：为什么 RTTI 只对多态类型适用？从 `vptr` 角度解释。

**答案**：

1. **动态类型信息挂在 `vtable` 上**。GCC/Itanium ABI 的 `vtable` 在第一个虚函数槽之前有一个 `type_info` 槽（`vptr[-1]`），里面记录这个 `vtable` 对应的完整类型。只有含虚函数的类才有 `vptr`/`vtable`，因此也只有多态类型的对象在运行期“知道”自己是谁。
2. **`typeid(*p)` 的多态语义依赖 `vptr`**。当 `*p` 是多态类型的泛左值时，编译器生成“读取 `p->vptr` → 取 `vptr[-1]` 的 `type_info`”的代码，得到动态类型；如果类型不是多态的，没有 `vptr` 可读，编译器只能按表达式的静态类型给出结果，甚至不求值（本作业的 `NBase`/`NDerived` 例子已实测）。
3. **`dynamic_cast` 的向下/交叉转换需要运行期继承图**。编译器要在运行期判断“源对象是否确实是目标类型（或是其派生类）”，并计算多继承下的子对象偏移，这些信息必须来自运行期类型描述；没有 `vptr` 就没有入口。对非多态类型做向下转换，编译器直接在编译期报错（`... is not polymorphic`），而不是运行期返回空。
4. **代价与取舍**。多态类型每个对象多一个 `vptr`，每个类多一张 `vtable`（含 `type_info`），这是 RTTI 的存储代价；`dynamic_cast` 还有运行期查找开销。非多态类型没有这些开销，但也失去了运行期类型识别能力。可以用 `-fno-rtti` 关闭 RTTI 以减小体积，但关闭后不能对多态类型使用 `dynamic_cast`/`typeid`。
5. **静态类型已知时不需要 RTTI**。`typeid` 作用于非多态表达式、或作用于指针本身（`typeid(p)`）时，结果在编译期就能确定，不依赖 `vptr`；只有“通过基类指针/引用访问多态对象”的场合才需要运行期信息。

一句话总结：RTTI 的运行期类型信息来源是 `vptr → vtable → type_info`，而 `vptr` 是虚函数机制的一部分；没有虚函数就没有 `vptr`，也就没有运行期动态类型可查。

### 6. 查资料：dynamic_cast 引用形式抛出的 bad_cast 如何捕获？

**题目**：查阅资料，说明 `dynamic_cast` 引用形式失败时抛出的 `bad_cast` 如何捕获（预习第 12 章异常）。

**答案**：

引用形式没有“空引用”可以表示失败，因此标准规定：`dynamic_cast<T&>(expr)` 在运行期转换失败时抛出 `std::bad_cast` 异常。`bad_cast` 定义在头文件 `<typeinfo>` 中，继承自 `std::exception`。

捕获方式：

```cpp
#include <typeinfo>

void tryCast(Base &ref) {
    try {
        Derived1 &d = dynamic_cast<Derived1 &>(ref);  // 失败抛 bad_cast
        d.hello();
    } catch (const std::bad_cast &e) {                // 按 const 引用捕获
        std::cout << "转换失败：" << e.what() << std::endl;
    }
}
```

要点：

- 必须用 `try/catch` 包住引用转换；异常按类型匹配，`catch (const std::bad_cast&)` 能捕获 `bad_cast` 及其派生类。
- 建议按 `const` 引用捕获，避免对象切片和不必要的拷贝；`e.what()` 返回实现定义的说明文字，GCC/libstdc++ 下通常是 `"std::bad_cast"`，不要依赖它的具体内容做逻辑判断。
- 若写成 `catch (std::bad_cast e)`（按值），会发生切片，虽然 `bad_cast` 本身很小、通常也能工作，但不是推荐写法。
- `catch (...)` 也能兜底，但拿不到异常对象和信息；应优先捕获具体类型。
- 指针形式 `dynamic_cast<T*>` 失败返回 `nullptr`，**不抛异常**，不要用 `try/catch` 去接指针形式的失败。
- 如果源类型不是多态类型，`dynamic_cast` 的引用形式在**编译期**就报错，根本不会走到运行期异常。
- 不要把空指针解引用后绑定到引用再转换：对空指针解引用是未定义行为，`bad_cast` 只负责“类型不匹配”，不负责空指针。

**运行结果**（`src/06_dynamic_cast_ref_badcast`）：

```text
--- 绑定 Derived1 ---
引用转换成功，对象确实是 Derived1
  Derived1::hello()
--- 绑定 Derived2 ---
引用转换失败，捕获 std::bad_cast：what() = "std::bad_cast"
--- 绑定 Base ---
引用转换失败，捕获 std::bad_cast：what() = "std::bad_cast"

对照：指针形式失败返回 nullptr，不抛异常
dynamic_cast<Derived1*>(&d2) = 0（nullptr）
```

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/03_typeid_dynamic` | 进阶题 3 | 例 8-9/8-10：`typeid(*p)` 动态类型、`dynamic_cast` 向下转型、非多态对照 |
| `src/04_exercise8_6` | 进阶题 4.1 | 习题 8-6：抽象 Shape 的面积/周长，验证虚析构 |
| `src/04_exercise8_7` | 进阶题 4.2 | 雇员工资管理：虚基类、多重继承、`pay()` 覆盖与运行时多态 |
| `src/06_dynamic_cast_ref_badcast` | 挑战题 6 | 引用形式失败抛出/捕获 `std::bad_cast`，并与指针形式对照 |

## 编译与运行说明

每个目录独立编译：

```bash
cd src/03_typeid_dynamic
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

本机为 MinGW-w64 GCC 8.1.0（C++17）。`typeid(...).name()` 的修饰名和 `__cxa_demangle` 都是 GCC/libstdc++ 的实现行为，MSVC 等编译器输出可能不同；README 中保留原始输出并明确标注，没有把修饰名伪造成可读类名。所有输出均为实际运行后记录（GBK 控制台输出转 UTF-8）。

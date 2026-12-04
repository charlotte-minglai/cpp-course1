# 第 27 次课后作业：多态与动态绑定

> 题目见 [题目.png](题目.png)。

说明：任务卡第 3、4 题引用了课堂上的指针示例和 `Student` 示例，题目没有附完整代码。本作业按“基类 + 派生类 + 虚函数”的典型结构重建了这两个示例，并在 README 中明确标注重建部分；所有输出均来自 `src/` 中实际编译运行结果（MinGW-w64 g++ 8.1.0，`-std=c++17 -Wall -Wextra -fexec-charset=GBK`）。

## 基础题（必做）

### 1. 默写多态的定义与“四种多态类型”

**题目**：写出多态的定义，并说明 C++ 中四种多态类型。

**答案**：

**多态（polymorphism）**：同一消息（同一函数调用接口、同一运算符或同一模板）作用于不同类型的对象时，产生与对象类型相适应的不同行为。通俗地说，就是“一个接口，多种实现”。多态让调用者只依赖抽象接口，而不必为每种具体类型写一份分支代码。

C++ 中通常分为四种多态：

| 类型 | 英文 | 含义 | 例子 | 绑定时机 |
| --- | --- | --- | --- | --- |
| 强制多态 | coercion | 编译器按规则把一种类型隐式转换成另一种类型，使操作得以进行 | `int` 与 `double` 相加时 `int` 转成 `double`；派生类指针转成基类指针 | 编译期 |
| 重载多态 | overloading（ad-hoc） | 同一名字的函数/运算符有多个版本，按实参类型和个数选择 | `print(int)` / `print(string)`；`operator+` 对复数、字符串的不同实现 | 编译期（重载解析） |
| 参数多态 | parametric | 用类型参数编写一份代码，实例化成多种具体类型 | 函数模板 `template<class T> T max(T,T)`、类模板 `vector<T>` | 编译期（模板实例化） |
| 包含多态 | inclusion | 派生类对象通过基类指针/引用被当作基类使用，虚函数在运行时选择派生类版本 | `Base* p = new Derived; p->f();` | 运行期（动态绑定） |

前三种在编译期就能确定调用哪个实现；只有“包含多态”需要运行时的动态绑定，也就是本次作业的重点。需要注意：C++ 的虚函数机制只服务于包含多态；函数重载和模板虽然也叫多态，但和虚表无关。

### 2. 说出静态绑定与动态绑定的时机差异

**题目**：比较静态绑定与动态绑定的发生时机和决定因素。

**答案**：

| 对比项 | 静态绑定（早绑定） | 动态绑定（晚绑定） |
| --- | --- | --- |
| 发生时机 | 编译期/链接期 | 运行期 |
| 决定依据 | 变量/表达式的**静态类型**（声明类型）、实参类型、函数名 | 指针/引用所指对象的**动态类型**（实际对象类型） |
| 典型场景 | 普通函数调用、非虚成员函数、函数重载、运算符重载、模板实例化、默认参数 | 通过基类指针或引用调用**虚函数** |
| 实现方式 | 直接生成 `call 函数地址`，可内联、可常量传播 | 对象内有 `vptr`，调用时查 `vtable` 取函数地址，间接调用 |
| 优点 | 快、可优化、可内联 | 灵活，能在不改调用代码的情况下扩展新类型 |
| 缺点 | 扩展性差，新增类型要改调用处 | 有查表/间接调用成本，通常不能内联 |

补充几点容易混淆的规则：

- 默认参数的值按**静态类型**确定；即使虚函数动态绑定到派生类版本，默认参数仍取基类声明中的值。
- 在构造函数/析构函数中调用虚函数，动态类型被限定为当前构造/析构的类，不会派发到更派生的版本。
- `final` 类/函数、编译器能证明动态类型的场合，可能发生去虚化（devirtualization），把动态绑定优化成静态绑定。
- 动态绑定只对“通过指针或引用调用虚函数”生效；用对象本身调用（`obj.f()`）仍是静态绑定，而且把派生类对象赋给基类对象会发生切片。

## 进阶题（熟练）

### 3. 给定代码，标出每个指针的静态类型与动态类型

**题目**：给出若干基类/派生类指针，标出静态类型和动态类型，并说明调用结果。

**答案**：本题重建的代码如下（完整代码见 `src/01_static_dynamic_type`）：

```cpp
struct Base {
    virtual ~Base() = default;
    virtual void f() const { std::cout << "Base::f\n"; }
};
struct Derived : Base {
    void f() const override { std::cout << "Derived::f\n"; }
};
struct Further : Derived {
    void f() const override { std::cout << "Further::f\n"; }
};

Base b; Derived d; Further f;
Base* p1 = &b;
Base* p2 = &d;
Base* p3 = &f;
Derived* p4 = &f;
Base* p5 = p4;
```

| 指针 | 声明/初始化 | 静态类型 | 动态类型 | `p->f()` 实际调用 |
| --- | --- | --- | --- | --- |
| `p1` | `Base* p1 = &b;` | `Base*` | `Base` | `Base::f` |
| `p2` | `Base* p2 = &d;` | `Base*` | `Derived` | `Derived::f`（动态绑定） |
| `p3` | `Base* p3 = &f;` | `Base*` | `Further` | `Further::f`（动态绑定） |
| `p4` | `Derived* p4 = &f;` | `Derived*` | `Further` | `Further::f`（动态绑定） |
| `p5` | `Base* p5 = p4;` | `Base*` | `Further` | `Further::f`（动态绑定） |

判断方法：**静态类型看声明**（`p1` 声明为 `Base*`，所以静态类型就是 `Base*`；`p4` 声明为 `Derived*`，静态类型就是 `Derived*`）；**动态类型看它实际指向的对象**（`p2` 指向 `Derived` 对象，动态类型就是 `Derived`）。`p5` 由 `p4` 隐式向上转换而来，静态类型变成 `Base*`，但实际对象仍是 `Further`，所以动态类型不变。

程序用 `typeid` 验证：对指针本身 `typeid(p).name()` 得到的是**静态类型**（`Base*`/`Derived*`），对所指对象 `typeid(*p).name()` 得到的是**动态类型**（需要基类有虚函数，RTTI 才能识别多态对象）。输出中的名字经过 `abi::__cxa_demangle` 还原，便于阅读。

**运行结果**（`src/01_static_dynamic_type`）：

```text
==== 五个指针的静态类型与动态类型 ====
[p1] 静态类型 Base*，动态类型 Base
    typeid(p).name()  = Base*（指针本身的静态类型）
    typeid(*p).name() = Base（p 所指对象的动态类型）
    p->f() -> Base::f
[p2] 静态类型 Base*，动态类型 Derived
    typeid(p).name()  = Base*（指针本身的静态类型）
    typeid(*p).name() = Derived（p 所指对象的动态类型）
    p->f() -> Derived::f
[p3] 静态类型 Base*，动态类型 Further
    typeid(p).name()  = Base*（指针本身的静态类型）
    typeid(*p).name() = Further（p 所指对象的动态类型）
    p->f() -> Further::f
[p4] 静态类型 Derived*，动态类型 Further
    typeid(p).name()  = Derived*（指针本身的静态类型）
    typeid(*p).name() = Further（p 所指对象的动态类型）
    p->f() -> Further::f
[p5] 静态类型 Base*，动态类型 Further
    typeid(p).name()  = Base*（指针本身的静态类型）
    typeid(*p).name() = Further（p 所指对象的动态类型）
    p->f() -> Further::f

==== 引用与对象切片 ====
Base& r = f; typeid(r).name() = Further，r.f() -> Further::f
Base sliced = f; typeid(sliced).name() = Base，sliced.f() -> Base::f

==== 值传递、引用传递、指针传递 ====
按值传递 f：   Base::f
按引用传递 f： Further::f
按指针传递 f： Further::f
```

补充说明：`Base& r = f;` 是引用绑定，不产生新对象，`r` 的动态类型仍是 `Further`，所以虚调用得到 `Further::f`；`Base sliced = f;` 是**对象切片**，只复制 `Base` 子对象，`sliced` 的动态类型就是 `Base`，虚调用也只能得到 `Base::f`。按值传参 `callByValue(f)` 同样发生切片，输出 `Base::f`；按引用/指针传参保持动态类型，输出 `Further::f`。这也是“多态必须通过指针或引用”的原因。

### 4. 解释 Student 示例中五次调用的输出原因

**题目**：分析 `Student` 示例中五次调用分别输出什么，并解释原因。

**答案**：教材原例没有随任务卡提供，以下按“基类 `Student` + 派生类 `Undergraduate`/`Graduate`，`display` 为虚函数、`category` 为非虚函数”的典型结构重建（完整代码见 `src/02_student_five_calls`）。五次调用及输出如下：

| 序号 | 调用 | 指针/对象的静态类型 | 动态类型 | 绑定方式 | 输出 |
| --- | --- | --- | --- | --- | --- |
| 1 | `Student s("张三"); s.display();` | `Student` | `Student` | 静态/动态一致 | `Student::display 张三` |
| 2 | `Undergraduate u("李四"); u.display();` | `Undergraduate` | `Undergraduate` | 静态/动态一致 | `Undergraduate::display 李四` |
| 3 | `Student* p = &u; p->display();` | `Student*` | `Undergraduate` | 虚函数，动态绑定 | `Undergraduate::display 李四` |
| 4 | `Graduate g("王五"); Student& r = g; r.display();` | `Student&` | `Graduate` | 虚函数，动态绑定 | `Graduate::display 王五` |
| 5 | `p->category();`（`p` 仍指向 `u`） | `Student*` | `Undergraduate` | 非虚函数，静态绑定 | `Student::category（非虚）` |

逐条解释：

1. 第 1 次用 `Student` 对象直接调用，静态类型和动态类型都是 `Student`，无论 `display` 是否虚函数，都调用 `Student::display`。
2. 第 2 次用 `Undergraduate` 对象直接调用，静态类型和动态类型都是 `Undergraduate`，编译器直接选中 `Undergraduate::display`；这是一次普通的静态绑定，不需要查虚表。
3. 第 3 次通过 `Student*` 调用虚函数 `display`。指针的静态类型是 `Student*`，但它实际指向 `Undergraduate` 对象；运行时通过对象的 `vptr` 找到 `Undergraduate` 的虚表，调用 `Undergraduate::display`。这就是动态绑定，也是多态的核心。
4. 第 4 次通过 `Student&` 绑定 `Graduate` 对象。引用和指针一样保持动态类型，虚调用派发到 `Graduate::display`。引用不是对象，不会切片。
5. 第 5 次调用 `category()`，但它**不是虚函数**。非虚函数的调用目标在编译期由指针的静态类型 `Student*` 决定，编译器直接生成 `Student::category` 的调用，完全不看动态类型；即使 `p` 指向 `Undergraduate`，也不会调用 `Undergraduate::category`。这说明“通过基类指针调用”本身不等于多态，只有虚函数才有多态。

**运行结果**（`src/02_student_five_calls`）：

```text
[1] Student 值对象：s.display()
Student::display 张三

[2] Undergraduate 值对象：u.display()
Undergraduate::display 李四

[3] 基类指针指向 Undergraduate：p->display()
Undergraduate::display 李四

[4] 基类引用绑定 Graduate：r.display()
Graduate::display 王五

[5] 基类指针调用非虚函数：p->category()
Student::category（非虚）

说明：第 1、2 次是静态类型与动态类型相同的直接调用；第 3、4 次通过基类指针/引用触发动态绑定；
第 5 次 category 不是虚函数，只看指针的静态类型 Student*，所以输出 Student 版本。
```

## 挑战题（拓展）

### 5. 思考：为什么动态绑定“更灵活但更慢”？（从查表成本角度）

**题目**：从虚表查找和运行时开销的角度解释动态绑定的优缺点。

**答案**：

**为什么更灵活**：调用方只写 `p->settle()` 或 `p->display()`，不关心 `p` 指向哪个派生类。新增一个派生类时，只要实现同样的虚函数，原有循环、容器和调用代码一行都不用改（开闭原则）。这适合插件、GUI 事件、账户结算等“运行时才知道具体类型”的场景。静态绑定则必须在编译期知道调用哪个函数，新增类型往往要改 `switch`/`if` 分支。

**为什么更慢**（从查表成本看）：

1. **对象里多一个 `vptr`**：每个含虚函数的对象通常有一个指向虚表的指针（x86-64 上 8 字节），空类本来只占 1 字节，加了虚函数后对象变成 8/16 字节；每个类还有一张 `vtable`，里面按固定槽位存放虚函数地址。
2. **每次虚调用要做间接寻址**：典型序列是“取对象首地址的 `vptr` → 用函数槽位偏移取函数地址 → 间接跳转”。这是两次相关的内存加载加一次间接分支，比直接 `call 固定地址` 多几个周期；如果 `vptr`/`vtable` 不在缓存里，还会有缓存缺失。
3. **阻碍优化**：编译器在编译期不知道目标函数，通常不能内联、不能做跨调用的常量传播、不能把循环体展开优化；而普通函数/非虚函数可以被内联甚至完全消掉。间接分支对 CPU 分支预测也不如直接调用友好。
4. **空间成本**：每个多态对象一个 `vptr`，每个多态类一张虚表；对象数量很大时，这部分内存不可忽略。
5. **但绝对开销通常不大**：虚调用只多几条指令，现代 CPU 的分支预测能很好地处理稳定的虚调用；真正的性能差异往往来自“不能内联”而不是查表本身。对性能敏感的紧密循环，才需要把虚调用移出循环或使用模板/`final`/去虚化。

**实测**（`src/03_virtual_overhead`）：用 5000 万次循环比较“通过基类指针调用虚函数”和“通过基类指针调用非虚函数”，两个函数都加 `noinline` 以隔离调用分派成本。

- 标准编译（未开优化，`-O0`）：虚调用约 1.48 ns/次，非虚调用约 1.52 ns/次，差异在测量噪声内。原因是 `-O0` 下两者都要经历完整的函数调用，调用开销压过了查表开销。
- 开 `-O2` 后：虚调用约 0.58 ns/次，非虚调用约 0.30 ns/次，虚调用约为直接调用的 1.9 倍；5000 万次累计差约 14 ms。`sizeof(VirtualBase)=16`（vptr 8 + int 4 + 对齐填充 4），`sizeof(StaticBase)=4`，也直观看到 `vptr` 的空间成本。

**运行结果**（`src/03_virtual_overhead`，标准 `-O0` 编译）：

```text
调用次数 N = 50000000
虚函数调用耗时：73.94 ms，约 1.48 ns/次
非虚调用耗时：  75.97 ms，约 1.52 ns/次
差值：          -2.03 ms

对象大小（x86-64，MinGW g++ 8.1.0）：
sizeof(VirtualBase)    = 16 字节（含 vptr）
sizeof(VirtualDerived) = 16 字节
sizeof(StaticBase)     = 4 字节
sizeof(StaticDerived)  = 4 字节

说明：未开优化时两种调用都被函数调用开销主导，差距很小；开 -O2 并用 noinline 隔离调用后，间接调用与直接调用的分派成本差异显现。
```

**补充测量**（同一份源码加 `-O2` 编译为 `app_o2.exe`，仅用于观察查表成本）：

```text
调用次数 N = 50000000
虚函数调用耗时：29.11 ms，约 0.58 ns/次
非虚调用耗时：  14.96 ms，约 0.30 ns/次
差值：          14.16 ms

对象大小（x86-64，MinGW g++ 8.1.0）：
sizeof(VirtualBase)    = 16 字节（含 vptr）
sizeof(VirtualDerived) = 16 字节
sizeof(StaticBase)     = 4 字节
sizeof(StaticDerived)  = 4 字节

说明：未开优化时两种调用都被函数调用开销主导，差距很小；开 -O2 并用 noinline 隔离调用后，间接调用与直接调用的分派成本差异显现。
```

这些数字只说明趋势，不是绝对基准：不同编译器、优化级别、CPU、调用频率都会改变结果。结论是“虚调用有可测量的额外成本，但通常远小于一次 I/O 或复杂计算；用虚函数换来的扩展性在大多数业务代码里是值得的”。

### 6. 查资料：其他语言（Python/Java）的多态与 C++ 有何不同？

**题目**：比较 Python、Java 与 C++ 的多态机制。

**答案**：

| 维度 | C++ | Java | Python |
| --- | --- | --- | --- |
| 类型系统 | 静态类型，编译期检查 | 静态类型，编译期检查 + 运行时检查 | 动态类型，运行时检查 |
| 默认分派 | 非虚函数静态绑定，`virtual` 才动态绑定 | 实例方法默认虚（`final`/`static`/`private` 除外） | 所有方法都在运行时按对象查找 |
| 实现机制 | `vptr` + `vtable`，间接调用 | JVM 的 `invokevirtual`/`invokeinterface`，vtable/itable | 属性查找 + 方法解析顺序（MRO），`__getattribute__` |
| 是否要求继承 | 包含多态要求公有继承 + 虚函数 | 继承类或实现接口 | 不要求继承，鸭子类型：有同名方法即可 |
| 多重继承 | 支持类多继承（需处理菱形问题） | 类单继承，可实现多个接口 | 支持多继承，按 MRO 解析 |
| 参数多态 | 模板，编译期实例化，零运行时开销 | 泛型，类型擦除，编译期检查 | 动态类型天然支持，无需泛型；可用 `typing` 注解 |
| 值/引用语义 | 有值语义，对象切片是陷阱 | 对象都是引用，基本类型是值 | 一切皆对象引用 |
| 运算符多态 | 可重载大多数运算符 | 不支持运算符重载（`String +` 是特例） | 通过 `__add__` 等特殊方法重载 |
| 性能 | 最高，可内联、零成本抽象 | 较高，JIT 可优化，虚调用有 vtable | 较低，动态查找开销大 |
| 典型风险 | 切片、对象生命周期、未定义行为 | 空指针、类型转换异常 | 运行时 `AttributeError`，重构时缺少编译期保护 |

具体来说：

- **Python 的多态是“鸭子类型”**：只要对象有 `settle()` 方法就能调用，不要求继承某个基类，也不要求在编译期声明接口。灵活度最高，但拼写错误、方法缺失只能在运行时暴露；多继承按 MRO 查找，`super()` 的行为也与 C++ 不同。Python 的运算符重载通过 `__add__`、`__mul__` 等特殊方法实现，和 C++ 的 `operator+` 思路相似，但同样是运行时查找。
- **Java 的多态是“默认虚”**：普通实例方法默认就可以被重写，JVM 用 `invokevirtual` 查虚表；`final`、`static`、`private` 方法不参与动态分派。Java 只有类单继承，但可以实现多个接口，接口方法同样是动态分派。Java 泛型在编译后擦除，运行时没有 `vector<int>` 和 `vector<String>` 的区别；C++ 模板则为每组类型生成独立代码，性能更好但代码体积更大。
- **C++ 的多态是“按需付费”**：默认静态绑定，只有声明 `virtual` 才付出 `vptr` 和查表成本；这符合 C++ “零成本抽象”的理念，但也要求程序员理解静态类型、动态类型、切片和虚析构。C++ 还有模板带来的编译期参数多态，以及运算符重载带来的重载多态，机制比 Java/Python 更丰富，规则也更复杂。

一句话总结：Python 用“运行时查找”换灵活，Java 用“默认虚 + JVM”换开发效率，C++ 用“显式 virtual + 编译期多态”换性能和可控性。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_static_dynamic_type` | 进阶题 3 | 五个指针的静态/动态类型、引用、切片、值/引用/指针传参 |
| `src/02_student_five_calls` | 进阶题 4 | `Student` 示例的五次调用，虚函数与非虚函数对比 |
| `src/03_virtual_overhead` | 挑战题 5 | 虚调用 vs 非虚调用的微基准、`vptr` 空间开销；`app_o2.exe` 为 `-O2` 补充测量 |

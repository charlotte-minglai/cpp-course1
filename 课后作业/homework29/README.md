# 第 29 次课后作业：虚函数

> 题目见 [题目.png](题目.png)。

## 基础题（必做）

### 1. 虚函数的声明语法与生效条件

**题目**：写出虚函数的声明语法与生效条件。

**答案**：

（1）声明语法。在基类成员函数的声明前加 `virtual`：

```cpp
class Base {
public:
    virtual 返回类型 函数名(参数表) [const] [noexcept] [override] [final];
    virtual ~Base();                 // 虚析构函数
};

// 类外定义时不再写 virtual
返回类型 Base::函数名(参数表) [const] { /* ... */ }
```

要点：

- `virtual` 只写在类内的声明处，类外定义函数体时不能重复写 `virtual`。
- 派生类重写时，函数名、参数列表、`const` 限定必须与基类一致，返回类型相同（或协变：基类返回 `Base*`/`Base&`，派生类可返回 `Derived*`/`Derived&`）。建议在派生类声明后加 `override`，让编译器检查是否真的覆盖；加 `final` 可禁止再被重写。
- 派生类中的覆盖函数即使不写 `virtual` 也自动是虚函数，但显式写出可读性更好。

（2）生效条件。虚函数要产生“运行时多态”（动态绑定），必须同时满足：

1. **通过基类的指针或引用调用**：`Base *p = &d; p->f();` 或 `Base &r = d; r.f();`。如果直接用对象名 `d.f()`，即使 `f` 是虚函数，编译器也会按静态类型直接调用，不做运行期分派。
2. **基类中该函数声明为 `virtual`，且派生类构成覆盖（override）**：同名、同参数、同 `const`、返回类型兼容。仅仅是同名但参数不同，属于“隐藏”而不是覆盖，不会进入虚函数表槽位。
3. **调用发生在对象构造完成之后**：在构造函数或析构函数内部调用虚函数，只会调用当前正在构造/析构的那一层版本，不会分派到尚未构造或已经析构的派生类版本。

补充：虚函数调用通过对象的 `vptr` 找到类的 `vtable`，再取对应槽位的函数地址，因此比普通函数多一次间接寻址；不使用多态时不要滥用 `virtual`。

### 2. 不能作为虚函数的成员函数（至少 4 种）

**题目**：列举不能作为虚函数的成员函数（至少 4 种）。

**答案**：

1. **构造函数**。虚调用必须先取得对象的 `vptr`，而 `vptr` 正是在构造函数执行时（更准确地说，是基类/派生类各阶段构造开始时）才被写入的；对象尚未构造完成时没有可用的 `vptr`，无法完成动态分派。C++ 标准也明确规定构造函数不能是虚函数。
2. **静态成员函数**。静态成员函数没有 `this` 指针，不属于任何一个对象，也就没有对象的 `vptr` 可用；它的调用在编译期就由类名限定，和具体对象无关。
3. **友元函数**。友元函数不是类的成员函数，不能被派生类继承或重写；`virtual` 只能修饰类的非静态成员函数。
4. **成员函数模板**。例如 `template <typename T> void f(T);`。模板要在编译期根据实参类型实例化出数量不定的函数，而虚函数表的大小和槽位必须在编译期固定下来，两者矛盾。注意：类模板的**普通**成员函数可以是虚函数，不能成为虚函数的是“成员函数模板”。
5. **类外的普通非成员函数**（补充）。它们不在类的作用域内，没有覆盖关系，不能声明为 `virtual`。

说明：`inline` 虚函数在语法上是允许的，只是通过指针/引用进行虚调用时通常无法内联；不要把 `inline` 列入“不能为虚函数”的名单。析构函数可以是虚函数，而且基类的析构函数通常**应该**是虚函数。

## 进阶题（熟练）

### 3. 上机完成例 8-4 / 8-5，对比有无 virtual 的输出差异

**题目**：上机完成例 8-4、例 8-5，对比有 `virtual` 与没有 `virtual` 时程序输出的差异。

**答案**：例 8-4 和例 8-5 分别演示 `virtual` 的两处作用——虚函数实现运行时多态、虚析构保证派生类析构被调用。两个例子都做“有/无 `virtual`”的对照。

（1）例 8-4：虚函数 `display()`。同一个 `Base1`/`Base2`/`Derived` 层次、同一个 `fun(Base1 *)`：

```cpp
class Base1 {
public:
    virtual void display() const { cout << "Base1::display()" << endl; }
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

主函数构造 `Base1 base1; Base2 base2; Derived derived;`，依次调用 `fun(&base1); fun(&base2); fun(&derived);`。有 `virtual` 时，`ptr->display()` 在运行期查 `vptr`/`vtable`，按真实类型输出三种结果；把 `virtual` 去掉后，调用在编译期按 `Base1*` 静态绑定，三次都进入 `Base1::display()`。

（2）例 8-5：虚析构函数。`Base` 的析构函数写 `virtual`，`Derived` 的析构函数负责释放自己的资源：

```cpp
class Base {
public:
    virtual ~Base() { cout << "Base 析构" << endl; }
};
class Derived : public Base {
public:
    ~Derived() override { cout << "Derived 析构" << endl; }
};
Base *p = new Derived;
delete p;
```

有 `virtual` 时，`delete p` 先执行 `Derived::~Derived`，再执行 `Base::~Base`；把 `virtual` 去掉后，只执行 `Base::~Base`，`Derived::~Derived` 被跳过。标准上，“通过非虚析构的基类指针删除派生类对象”属于未定义行为，GCC 的实际表现就是只调用基类析构；这也是基类析构必须声明为 `virtual` 的原因。

**运行结果**（`src/03_virtual_compare`）：

```text
=== 例 8-4：display 是虚函数 ===
Base1::display()
Base2::display()
Derived::display()
=== 例 8-4 对照：display 不是虚函数 ===
Base1::display()
Base1::display()
Base1::display()
结论 1：virtual 让 fun() 中的调用推迟到运行期，按对象的真实类型分派；没有 virtual 时三个调用全部绑定到 Base1::display()。

=== 例 8-5：析构函数是虚函数（virtual ~Base）===
  Derived 构造
  Derived 析构
  Base 析构（virtual）
=== 例 8-5 对照：析构函数不是虚函数（~Base）===
  Derived 构造
  Base 析构（非 virtual）
结论 2：通过基类指针 delete 派生类对象时，基类析构必须是 virtual，否则只执行基类析构，派生类的析构和资源释放被跳过。
```

### 4. 为第 7 章作业的 Shape/Rectangle 体系加上虚 getArea() 并测试

**题目**：在第 7 章作业的 Shape/Rectangle 继承体系上增加虚函数 `getArea()`，并测试多态调用。

**答案**：`Shape` 提供 `virtual double getArea() const` 的默认实现（返回 0），`Rectangle` 用自己的宽高覆盖，`Square` 继承 `Rectangle` 并复用其面积公式。测试覆盖四种情形：

1. 基类指针数组 `Shape *shapes[3] = {&rect, &sq, &shape};`：动态绑定，分别进入 `Rectangle::getArea`、继承的 `Rectangle::getArea`、`Shape::getArea`。
2. 基类引用 `const Shape &ref = rect;`：同样动态绑定。
3. 对象切片 `Shape sliced = rect;`：只复制 `Shape` 子对象，`sliced` 是真正的 `Shape`，虚调用只可能进入 `Shape::getArea`，输出 0。
4. 直接对象调用 `rect.getArea()`：编译期已确定类型，进入 `Rectangle::getArea`。

这里故意让 `Shape::getArea` 有默认实现而不是纯虚函数，才能定义 `Shape shape;` 并演示对象切片；如果把它改成 `= 0`，`Shape` 成为抽象类，切片那一条就无法编译（见第 30 次作业的抽象类版本）。

**运行结果**（`src/04_shape_virtual_getarea`）：

```text
--- 1. 基类指针数组：动态绑定 ---
Rectangle 的面积 = 12.00
Square 的面积 = 6.25
Shape 的面积 = 0.00
--- 2. 基类引用：动态绑定 ---
ref 的实际类型 = Rectangle，面积 = 12.00
--- 3. 对象切片：静态绑定 ---
sliced 的实际类型 = Shape，面积 = 0.00
(sliced 是真正的 Shape 对象，虚调用也只能进入 Shape::getArea)
--- 4. 直接对象调用 ---
rect.getArea() = 12.00
```

## 挑战题（拓展）

### 5. 画出例 8-4 中三个对象的 vptr → vtable 示意图

**题目**：画出例 8-4 中三个对象的 `vptr → vtable` 示意图。

**答案**：在 GCC（Itanium C++ ABI，64 位）下，含虚函数的对象起始处存放一个 `vptr`；`vptr` 指向该类的 `vtable` 的“第一个虚函数槽”（称为 address point）。`vtable` 的前面还有两个固定槽：`[-2]` 是 offset-to-top（单继承时为 0），`[-1]` 是指向 `type_info` 的指针。例 8-4 的三个对象和它们的表如下：

```text
   base1                    base2                     derived
+-----------+            +-----------+             +-----------+
|  vptr     |            |  vptr     |             |  vptr     |
+-----+-----+            +-----+-----+             +-----+-----+
      |                        |                         |
      v                        v                         v
 vtable for Base1        vtable for Base2         vtable for Derived
+--------------------+   +--------------------+   +----------------------+
| [-2] 0 (offset)    |   | [-2] 0             |   | [-2] 0               |
| [-1] &typeid(Base1)|   | [-1] &typeid(Base2)|   | [-1] &typeid(Derived)|
| [0]  Base1::display|   | [0]  Base2::display|   | [0]  Derived::display|
+--------------------+   +--------------------+   +----------------------+
```

三个对象的 `vptr` 互不相同，分别指向三张不同的表；三张表的 `[0]` 槽分别存放三个不同版本的 `display()` 地址。因此 `fun(&derived)` 通过 `derived.vptr` 找到 Derived 的表，再取 `[0]`，就调到了 `Derived::display()`。

用 `src/05_vptr_layout` 实测（GCC 8.1.0，64 位；地址每次运行可能不同，但相对关系不变）：

```text
=== 例 8-4 三个多态对象 ===
Base1 base1:
  sizeof = 8，对象地址 = 0x61fe48，vptr = 0x4057d0
  vtable 地址       = 0x4057d0
  vt[-2] 偏移量     = 0
  vt[-1] type_info  = 0x405740，name() = 5Base1
  vt[0]  display()  = 0x403110
Base2 base2:
  sizeof = 8，对象地址 = 0x61fe40，vptr = 0x4057f0
  vtable 地址       = 0x4057f0
  vt[-2] 偏移量     = 0
  vt[-1] type_info  = 0x405750，name() = 5Base2
  vt[0]  display()  = 0x403150
Derived derived:
  sizeof = 8，对象地址 = 0x61fe38，vptr = 0x405810
  vtable 地址       = 0x405810
  vt[-2] 偏移量     = 0
  vt[-1] type_info  = 0x405770，name() = 7Derived
  vt[0]  display()  = 0x403190

=== 无 virtual 的对照（例 8-4 去掉 virtual 的类）===
plain::Base1   sizeof = 1（空类占 1 字节，无 vptr）
plain::Base2   sizeof = 1
plain::Derived sizeof = 1
对照：多态对象至少多出一个指针大小的 vptr，所以 sizeof 为 8。

结论：三个多态对象的 vptr 各不相同，分别指向 Base1/Base2/Derived 三张 vtable；同一张表的 vt[0] 指向各自版本的 display()。
```

再用 `nm -C app.exe` 查符号表，可以核对程序打印的函数地址：

```text
0000000000403110 T Base1::display() const
0000000000403150 T Base2::display() const
0000000000403190 T Derived::display() const
00000000004057c0 R vtable for Base1
00000000004057e0 R vtable for Base2
0000000000405800 R vtable for Derived
```

`vt[0]` 的 0x403110、0x403150、0x403190 与 `nm` 中三个 `display()` 的地址一一对应。`vtable for Base1` 符号在 0x4057c0，而程序里的 vptr 是 0x4057d0，正好相差 16 字节，就是 `[-2]`、`[-1]` 两个头部槽；这说明 `vptr` 指向的是表的 address point，而不是符号的起始地址。

注意：`vptr`/`vtable` 的布局是编译器的实现细节，C++ 标准没有规定，不同编译器、不同 ABI 可能不同；以上结论只对 GCC/Itanium ABI 成立。

### 6. 思考：为什么构造函数不能是虚函数？（从 vptr 赋值时机解释）

**题目**：为什么构造函数不能是虚函数？从 `vptr` 赋值时机解释。

**答案**：

1. **虚调用的前提是对象里已经有有效的 `vptr`**。编译器把 `p->f()`（`f` 为虚函数）翻译成类似“取出 `p` 所指对象起始处的 `vptr` → 用固定下标访问 `vtable` → 间接调用”的序列。没有 `vptr`，就无从查表。
2. **`vptr` 是构造函数执行时才写入的，而且分阶段写入**。创建一个 `Derived` 对象时，构造顺序是：先构造 `Base1` 基类子对象（此时编译器把 `vptr` 设为 Base1 的 vtable），再构造 `Base2` 子对象（`vptr` 改为 Base2 的 vtable），最后构造 `Derived` 自己的部分（`vptr` 改为 Derived 的 vtable）。也就是说，在构造过程中对象的动态类型是“逐步成长”的。
3. **如果构造函数是虚函数，就会形成鸡生蛋的循环**：要调用构造函数，必须先知道对象的动态类型，而这需要读 `vptr`；但对象的内存刚刚分配，`vptr` 还没有被任何构造函数写入，读到的只是未初始化的字节。因此无法在对象构造完成之前完成动态分派。
4. **构造函数的调用本来就由编译器静态确定**。创建 `Derived d;` 时，编译器知道要调用 `Derived::Derived()`，并在其初始化列表中按固定顺序调用基类构造函数；这与虚函数“运行期按动态类型选择”的机制正好相反，也不需要虚机制。
5. **标准规定**：构造函数不能声明为 `virtual`，也不能是纯虚函数。析构函数则可以是虚函数，而且基类析构函数应当是虚函数：析构时 `vptr` 仍然有效，且 `delete Base*` 需要先调用派生类析构、再逐层调用基类析构。

补充现象：在构造函数（或析构函数）中调用虚函数，**不会**分派到派生类版本，只会调用当前构造层次的那一版。例如在 `Base1` 的构造函数里调用 `display()`，即使最终创建的是 `Derived` 对象，也只会输出 `Base1::display()`，因为此时 `vptr` 还指向 Base1 的 vtable。如果确实需要“运行时创建不同类型对象”，应使用工厂函数或虚 `clone()` 模式，而不是虚构造函数。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/03_virtual_compare` | 进阶题 3 | 例 8-4 虚函数分派 + 例 8-5 虚析构，各有/无 virtual 对照 |
| `src/04_shape_virtual_getarea` | 进阶题 4 | Shape/Rectangle/Square 的虚 `getArea()`，含指针、引用、切片测试 |
| `src/05_vptr_layout` | 挑战题 5 | 读取对象的 vptr 与 vtable 头部槽，配合 `nm` 验证布局 |

## 编译与运行说明

每个目录均可独立编译：

```bash
cd src/03_virtual_compare
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

本机为 MinGW-w64 GCC 8.1.0，仅支持到 C++17。源码按 UTF-8 保存，`-fexec-charset=GBK` 让中文在 Windows 控制台按 GBK 正常显示；上面 README 中的运行结果是实际运行后转成 UTF-8 记录的，内容与终端输出一致。`src/05_vptr_layout` 依赖 GCC 的 Itanium ABI 布局，不可移植。

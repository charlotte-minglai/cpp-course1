# 第 23 次课后作业：类型兼容与对象切片

> 题目见 [题目.png](题目.png)。

本次作业讨论公有继承下的类型兼容规则、`Base b = d;` 的切片过程，以及“为什么通过基类指针调用非虚函数不会走到派生类版本”。最后通过 `dynamic_cast` 了解安全的向下转换。

## 基础题（必做）

### ① 默写类型兼容规则的三条表现

**题目**：默写类型兼容规则的三条表现。

**答案**：

在**公有继承**且派生类与基类之间没有歧义的前提下，派生类对象可以当作基类对象使用，具体表现为三条：

1. **派生类对象可以初始化/赋值给基类对象**：

```cpp
Derived d;
Base b = d;        // 或 Base b; b = d;
```

这时只复制 `d` 中的基类子对象，派生类新增的成员被丢弃，称为**对象切片（object slicing）**。

2. **派生类对象可以初始化基类引用**：

```cpp
Derived d;
Base &ref = d;         // 非 const 引用
const Base &cref = d;  // const 引用
```

引用绑定的是 `d` 的基类子对象，但引用背后仍是完整的 `d`；通过 `ref` 修改基类成员会真的修改 `d`，不会发生复制。

3. **派生类对象的地址可以赋给基类指针**：

```cpp
Derived d;
Base *p = &d;
```

指针指向 `d` 的基类子对象（通常位于 `d` 的起始处或某个固定偏移），通过 `p` 只能访问基类成员；派生类新增成员对 `p` 不可见。

**共同前提与限制：**

- 必须是公有继承；protected/private 继承在类外不能隐式向上转换。
- 反过来不成立：基类对象/指针不能隐式转换成派生类（需要 `dynamic_cast` 或 `static_cast`，且后者不安全）。
- 通过基类名字只能访问基类中存在的成员，不能访问派生类新增成员。
- 类型兼容是“静态类型”的转换：转换后表达式的静态类型是基类，编译器只按基类接口检查。

**运行结果**（`src/01_type_compat_rules`）：

```text
=== rule 1: Base obj = der; ===
obj.b=1 (only the Base part is copied, d is lost)
sizeof(Base)=4, sizeof(Derived)=8

=== rule 2: Base& ref = der; ===
after ref.b=100: der.b=100, obj.b=1 (obj is an independent copy)

=== rule 3: Base* ptr = &der; ===
Base::showBase, b=100

through base name only Base members are visible.
Derived::showDerived, b=100, d=2
```

结果验证了三条规则的区别：`obj` 是独立副本，改 `ref.b` 影响原对象 `der`，`ptr` 只能调用基类接口。

### ② 写出“派生类对象初始化基类引用”的语句

**题目**：写出“派生类对象初始化基类引用”的语句。

**答案**：

```cpp
Derived d;              // 派生类对象
Base &b = d;            // 用派生类对象初始化基类引用（非 const）
const Base &cb = d;     // 用派生类对象初始化常基类引用
```

也可以出现在函数调用中：

```cpp
void useBase(Base &b);       // 形参是基类引用
void useConstBase(const Base &b);

Derived d;
useBase(d);                  // 实参是派生类对象，隐式绑定到 Base&
useConstBase(d);             // 绑定到 const Base&
```

要点：

- 引用绑定后，`b` 的静态类型是 `Base&`，只能调用基类接口；但 `b` 引用的是 `d` 的基类子对象，通过 `b` 修改基类成员会反映到 `d` 上。
- **不会发生切片**：引用不是对象，没有复制；`d` 的派生类部分仍然存在，只是通过 `b` 看不见。
- 反向不成立：`Base b; Derived &rd = b;` 编译错误，基类对象不能绑定到派生类引用。
- 必须是公有继承；protected/private 继承在类外不能这样绑定。

### ③ 预测例 7-3 的完整输出并上机验证

**题目**：预测教材例 7-3 的完整输出并上机验证。

**答案**：

例 7-3 的代码结构：

```cpp
class Base1 {
public:
    void display() const { cout << "Base1::display()" << endl; }
};
class Base2 : public Base1 {
public:
    void display() const { cout << "Base2::display()" << endl; }
};
class Derived : public Base2 {
public:
    void display() const { cout << "Derived::display()" << endl; }
};

void fun(Base1 *ptr) {
    ptr->display();
}

int main() {
    Base1 base1;
    Base2 base2;
    Derived derived;
    fun(&base1);
    fun(&base2);
    fun(&derived);
}
```

**预测**：三行都是 `Base1::display()`。

理由：`fun` 的形参静态类型是 `Base1*`。`ptr->display()` 的成员名字查找在编译期按 `Base1` 进行，只找到 `Base1::display`；`display()` 不是虚函数，编译器直接生成对 `Base1::display` 的调用，不会查看对象的动态类型。实参 `&base2`、`&derived` 虽然发生了派生类到基类的指针转换，但转换只调整地址，不改变 `ptr` 的静态类型。

**上机运行结果**（`src/02_example73_predict`）：

```text
Base1::display()
Base1::display()
Base1::display()

sizeof(Base1)=1, sizeof(Base2)=1, sizeof(Derived)=1 (no vptr, no virtual function)
```

预测与实测一致：三次都是 `Base1::display()`。最后一行是我额外加的诊断输出：三个类都没有数据成员、没有虚函数，所以 `sizeof` 都是 1，对象里没有虚函数表指针（vptr）。这也从侧面说明不存在运行期动态分派。

### ④ 画图解释 `Base b = d;` 的“切片”过程

**题目**：画图解释 `Base b = d;` 的“切片”过程。

**答案**：

设：

```cpp
class Base {
public:
    int id;
};
class Derived : public Base {
public:
    int extra;
};

Derived d;      // id=7, extra=99
Base b = d;     // 切片
```

对象布局与复制过程：

```text
        Derived d  (sizeof = 8)                 Base b  (sizeof = 4)
   +-------------------------------+        +----------------+
   | Base 子对象                    |        |                |
   |   id    = 7    offset 0       | --复制-->| id = 7         |
   +-------------------------------+        +----------------+
   | Derived 新增部分               |             ^
   |   extra = 99   offset 4       |             |
   +-------------------------------+        只复制 Base 子对象，
                                            extra 被丢弃（切片）
```

更准确地说，`Base b = d;` 调用的是 `Base` 的拷贝构造函数 `Base(const Base&)`。编译器把 `d` 隐式转换成 `const Base&`，绑定到 `d` 的基类子对象上，然后只按 `Base` 的大小和成员逐字节/逐成员复制。`Derived::extra` 不在 `Base` 的布局里，根本不会被复制，也无法从 `b` 找回。

本机运行结果（`src/03_slicing`）：

```text
sizeof(Base)=4, sizeof(Derived)=8
&d=0x61fe40, Base subobject of d=0x61fe40, offset=0
&b=0x61fe3c (a separate complete Base object)

before: b.id=7, d.id=7, d.extra=99
after b.id=1000: b.id=1000, d.id=7
after ref.id=55: d.id=55, d.extra=99
Base::show, id=1000
Derived::showDerived, id=55, extra=99
```

图示对应关系：

- `sizeof(Base)=4`、`sizeof(Derived)=8`：派生类对象比基类多一个 `int`。
- `&d` 与 `d` 的 `Base` 子对象地址相同，偏移为 0：基类子对象位于派生类对象的起始处（单继承、无虚函数的常见布局）。
- `&b` 是另一个独立的栈对象，和 `d` 不共享存储。
- 修改 `b.id` 不影响 `d.id`，证明 `b` 是副本。
- `Base &ref = d;` 不复制，`ref.id = 55` 后 `d.id` 也变成 55，且 `d.extra` 仍然是 99——引用没有切片。

切片的风险：把派生类对象按值传给“形参为基类对象”的函数、把派生类对象放进 `std::vector<Base>`、从返回 `Base` 的函数返回派生类对象，都会发生切片，派生类的额外状态和多态行为丢失。避免方法：用基类引用/指针传递，或使用 `std::reference_wrapper`/智能指针容器。

## 挑战题（拓展）

### ⑤ 思考：为什么 `ptr->display()` 不调用派生版本？（用内存布局解释）

**题目**：思考为什么 `ptr->display()` 不调用派生版本，并用内存布局解释。

**答案**：

原因有两层：**名字查找是静态的**，以及**非虚函数没有运行期分派机制**。

**（1）静态类型决定名字查找。** 在 `fun(Base1 *ptr)` 中，`ptr` 的静态类型是 `Base1*`。编译器处理 `ptr->display()` 时，在 `Base1` 的作用域里查找 `display`，找到 `Base1::display`。它不会、也无法在编译期知道 `ptr` 实际指向 `Base2` 还是 `Derived`——那是运行期信息。

**（2）`display()` 不是虚函数，调用在编译期绑定。** 非虚成员函数的调用不依赖对象的运行时类型，编译器直接生成“把 `this` 传给 `Base1::display`”的代码。本例中三个类都是空类（只有非虚成员函数），对象布局极其简单：

```text
Base1 对象: 1 字节（空类占位），没有 vptr
Base2 对象: 1 字节（Base1 子对象在偏移 0），没有 vptr
Derived 对象: 1 字节（Base2/Base1 子对象在偏移 0），没有 vptr
```

因为根本没有虚函数表指针，运行时也无从“查表分派”。`static_cast<Base1*>(&derived)` 的地址与 `&derived` 相同（偏移 0），传进 `fun` 后只是一个 `Base1*`，函数体里的调用目标早已固定。

**（3）汇编证据。** 用 `g++ -std=c++17 -S -O0` 编译 `src/04_static_binding_layout/main.cpp`，`fun` 的汇编为：

```asm
_Z3funP5Base1:
    pushq   %rbp
    movq    %rsp, %rbp
    subq    $32, %rsp
    movq    %rcx, 16(%rbp)
    movq    16(%rbp), %rcx
    call    _ZNK5Base17displayEv      # 直接调用 Base1::display()
    nop
    leave
    ret
```

没有从对象里取 vptr、没有间接跳转，只有一条直接 `call`。所以无论传入 `&base1`、`&base2` 还是 `&derived`，都执行同一份 `Base1::display`。

**（4）如果 display 是虚函数会怎样？** 编译器会在对象头部放 vptr，`ptr->display()` 变成“取 vptr → 取虚表中对应槽 → 间接调用”。此时 `ptr` 指向 `Derived` 对象，就会调用 `Derived::display`。但本章的 `display` 没有 `virtual`，`Derived::display` 只是**隐藏**了 `Base1::display`，不是覆盖（override），因此不参与动态分派。第 27、29 次作业会系统讲虚函数与动态绑定。

**运行结果**（`src/04_static_binding_layout`）：

```text
sizeof(Base1)=1, sizeof(Base2)=1, sizeof(Derived)=1
&derived=0x61fe4d, Base1 subobject offset=0 (base subobject starts at offset 0)
Base1::display()
Base1::display()
Base1::display()

All three calls print Base1::display(), because display() is
non-virtual and ptr's static type is Base1*.
```

### ⑥ 查资料：dynamic_cast 如何安全地做反向转换

**题目**：查阅资料，说明 `dynamic_cast` 如何安全地做反向转换。

**答案**：

**（1）前提：基类必须是多态类型。** `dynamic_cast` 依赖运行期类型信息（RTTI）。只有含至少一个虚函数的类（多态类型）才有虚函数表和完整的 RTTI；对非多态基类做向下转换，编译会报错。因此基类通常要有一个虚析构函数：

```cpp
class Base {
public:
    virtual ~Base() = default;
    virtual void who() const;
};
```

**（2）两种形式，失败行为不同：**

- **指针形式** `dynamic_cast<Derived*>(p)`：转换成功返回指向派生类子对象的指针；失败返回 `nullptr`。适合用 `if (Derived *d = dynamic_cast<Derived*>(p))` 判断。
- **引用形式** `dynamic_cast<Derived&>(*p)`：成功返回派生类引用；失败抛出 `std::bad_cast` 异常。因为引用不能为空，只能用异常报告失败。

**（3）运行时检查过程（概念上）：**

1. 取出 `p` 所指对象的动态类型信息（通过 vptr 找到 `type_info`/类层次结构）。
2. 在运行期判断该动态类型是否是 `Derived` 或 `Derived` 的派生类。
3. 若是，计算并返回 `Derived` 子对象的地址（可能需要在对象内做指针偏移，尤其是多继承/虚继承）。
4. 若不是，指针形式返回空，引用形式抛 `bad_cast`。

它检查的是**对象的动态类型**，不是指针的静态类型，因此比 `static_cast` 安全。`static_cast<Derived*>(p)` 只做编译期地址调整，不检查 `*p` 到底是不是 `Derived`；如果实际对象是别的类型，解引用就是未定义行为。

**（4）适用的转换方向：**

- 向上转换（派生→基类）：隐式转换即可，`static_cast` 也行，不需要 `dynamic_cast`。
- 向下转换（基类→派生类）：`dynamic_cast` 安全，失败可检测。
- 交叉转换（多重继承中一个基类→另一个基类）：`dynamic_cast` 可以，`static_cast` 不行。
- `dynamic_cast<void*>(p)`：返回指向**最派生对象**起始地址的 `void*`，可用于判断两个基类指针是否指向同一完整对象。

**（5）代价与限制：**

- 需要 RTTI（编译器默认开启；`-fno-rtti` 会禁用，`dynamic_cast` 无法使用）。
- 有运行期开销（查表/遍历类层次），频繁调用时需权衡；某些嵌入式/游戏项目会关闭 RTTI。
- 只能用于多态类型；对非多态类型编译失败。
- 设计上应尽量用虚函数实现多态，`dynamic_cast` 是“不得已的向下转换”，滥用会破坏抽象。

**运行结果**（`src/05_dynamic_cast_downcast`）：

```text
=== p1 points to a real Derived ===
dynamic type: 7Derived
  pointer cast succeeded: Derived-specific operation
  reference cast succeeded: Derived-specific operation

=== p2 points to an Other ===
dynamic type: 5Other
  pointer cast failed, returned nullptr
  reference cast threw bad_cast: std::bad_cast

static_cast<Derived*>(p2) returned non-null, but *p2 is not a Derived; dereferencing it is undefined behavior.
checked downcast refused to treat Other as Derived.
```

说明：

- `typeid(*p).name()` 在 GCC/Itanium ABI 下返回**经过名称修饰**的字符串：`7Derived` 表示长度 7 的 `Derived`，`5Other` 表示长度 5 的 `Other`。不要依赖 `name()` 的具体格式做逻辑判断。
- `p2` 实际指向 `Other`，`dynamic_cast<Derived*>` 返回 `nullptr`，引用形式抛出 `std::bad_cast`。
- `static_cast` 虽然返回了非空指针，但 `*p2` 并不是 `Derived`，解引用它是未定义行为；这正是不能用 `static_cast` 做不安全向下转换的原因。
- 最后用 `if (Derived *ok = dynamic_cast<Derived*>(p2))` 先检查再使用，是推荐的写法。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_type_compat_rules` | 基础题 ① | 三条类型兼容规则：对象、引用、指针；切片与独立副本 |
| `src/02_example73_predict` | 进阶题 ③ | 例 7-3 完整复现，验证三行 `Base1::display()` |
| `src/03_slicing` | 进阶题 ④ | `Base b = d;` 的地址、sizeof、副本独立性，切片图示的数据来源 |
| `src/04_static_binding_layout` | 挑战题 ⑤ | 对象布局、基类子对象偏移、汇编直接调用证据 |
| `src/05_dynamic_cast_downcast` | 挑战题 ⑥ | 指针/引用两种 `dynamic_cast`，失败返回空/抛异常，对比 `static_cast` |

## 编译与运行

```bash
cd src/01_type_compat_rules
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

汇编验证命令（可选，不生成提交文件）：

```bash
cd src/04_static_binding_layout
g++ -std=c++17 -S -O0 -fno-asynchronous-unwind-tables main.cpp -o main.s
# 查看 fun 的 call 指令
```

本次作业的 5 个程序均已在 MinGW-w64 g++ 8.1.0、`-std=c++17` 下编译通过并实际运行，README 中的输出与汇编片段均为本机真实结果。地址值（如 `0x61fe40`）随运行环境和栈布局变化，偏移量（0）和 `sizeof` 才是稳定的观察点。

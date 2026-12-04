# 第 24 次课后作业：多继承与虚基类

> 题目见 [题目.png](题目.png)。

本次作业从多继承的成员二义性出发，先用作用域分辨符区分不同基类的同名成员，再分析菱形继承为什么产生两份 `var0`，最后用虚基类消除冗余，并从对象布局和编译器实现（vbptr / vtable）层面理解虚继承。

## 基础题（必做）

### ① 用作用域分辨符改写：访问 Base2 版本的 fun()（对象与指针各写一次）

**题目**：用作用域分辨符改写，访问 `Base2` 版本的 `fun()`，对象与指针各写一次。

**答案**：

教材例 7-6 的结构是：

```cpp
class Base1 { public: int var; void fun(); };
class Base2 { public: int var; void fun(); };
class Derived : public Base1, public Base2 {
public:
    int var;
    void fun();
};
```

`Derived` 自己也有 `var/fun`，两个基类也各有 `var/fun`。不加限定地写 `d.fun()`，调用的是 `Derived::fun`（派生类作用域优先，同时隐藏了两个基类的 `fun`）；要访问 `Base2` 的版本，必须用作用域分辨符 `Base2::`：

```cpp
Derived d;
Derived *p = &d;

// 对象方式
d.Base2::fun();
d.Base2::var = 3;

// 指针方式
p->Base2::fun();
p->Base2::var = 4;
```

完整可运行示例见 `src/01_scope_qualifier`，其中还演示了 `d.Base1::fun()`、`d.fun()` 以及三个独立的 `var`。

**运行结果**（`src/01_scope_qualifier`）：

```text
=== unqualified: Derived's own members ===
Member of Derived, var=1

=== object + scope qualifier ===
Member of Base1, var=2
Member of Base2, var=3

=== pointer + scope qualifier ===
Member of Base2, var=4
Member of Base1, var=2

three independent var members:
d.Base1::var=2, d.Base2::var=4, d.var=1
sizeof(Derived)=12
```

说明：

- `d.fun()` 调用 `Derived::fun`，因为派生类作用域的名字优先，两个基类的 `fun` 被隐藏。
- `d.Base1::fun()` / `d.Base2::fun()` 明确指定走哪个基类子对象；`p->Base2::fun()` 与 `d.Base2::fun()` 等价，`p` 的静态类型是 `Derived*`，仍可写基类限定。
- 三个 `var` 是三块独立存储：`sizeof(Derived)=12`（3 个 `int`），修改 `d.Base1::var` 不会影响 `d.Base2::var` 或 `d.var`。
- 作用域分辨符解决的是“名字二义性”，不解决“数据冗余”：两个基类各自的对象状态仍然存在。

### ② 说明 d.var0 在菱形普通继承下为什么编译失败

**题目**：说明 `d.var0` 在菱形普通继承下为什么编译失败。

**答案**：

例 7-7 的继承关系：

```text
          Base0  (var0, fun0)
         /      \
     Base1      Base2        （都是 public 普通继承）
         \      /
         Derived
```

```cpp
class Base0 { public: int var0; void fun0(); };
class Base1 : public Base0 { public: int var1; };
class Base2 : public Base0 { public: int var2; };
class Derived : public Base1, public Base2 { public: int var; };
```

普通继承（非虚继承）下，每个派生类对象都**内嵌**一份完整的基类子对象：

- `Base1` 子对象里有一份 `Base0`（含 `var0/fun1`... 即 `var0/fun0`）；
- `Base2` 子对象里也有一份 `Base0`；
- `Derived` 同时包含 `Base1` 和 `Base2` 子对象，于是包含**两份** `Base0`，即两份 `var0`、两份 `fun0`。

表达式 `d.var0` 进行非限定名字查找时，在 `Derived` 的作用域中找到两个候选：`Base1` 路径来的 `Base0::var0` 和 `Base2` 路径来的 `Base0::var0`。二者访问权限相同、优先级相同，编译器无法选择，于是报“二义性（ambiguous）”。`d.fun0()` 同理。

本机实际编译错误（完整输出见 `src/02_diamond_ambiguous_compile_error/说明.md`）：

```text
main.cpp:29:7: error: request for member 'var0' is ambiguous
     d.var0 = 2;
       ^~~~
main.cpp:8:16: note: candidates are: 'int Base0::var0'
main.cpp:8:16: note:                 'int Base0::var0'
main.cpp:30:7: error: request for member 'fun0' is ambiguous
     d.fun0();
       ^~~~
main.cpp:9:10: note: candidates are: 'void Base0::fun0()'
main.cpp:9:10: note:                 'void Base0::fun0()'
```

解决办法有两种：

1. **作用域分辨符**：`d.Base1::var0 = 2; d.Base2::var0 = 3;`。能编译，但仍是两份数据，容易不一致；这正是“冗余”问题。
2. **虚基类**：让 `Base1`、`Base2` 在第一级继承时写 `virtual public Base0`，使 `Derived` 只保留一份 `Base0`，`d.var0` 直接可用（见下一题）。

两者的区别：作用域分辨符只是消除**名字**的二义性；虚基类消除的是**对象布局**上的重复。

## 进阶题（熟练）

### ③ 把例 7-7 改成虚基类版本并上机验证 d.var0 可直接访问

**题目**：把例 7-7 改成虚基类版本，并上机验证 `d.var0` 可以直接访问。

**答案**：

只需在 `Base1`、`Base2` 继承 `Base0` 时加 `virtual`：

```cpp
class Base0 {
public:
    int var0;
    void fun0();
};

class Base1 : virtual public Base0 {   // 第一级继承就声明 virtual
public:
    int var1;
};

class Base2 : virtual public Base0 {   // 两条路径都必须是 virtual
public:
    int var2;
};

class Derived : public Base1, public Base2 {
public:
    int var;
    void fun();
};
```

此时 `Derived` 对象中只有**一份** `Base0` 子对象，`d.var0` 和 `d.fun0()` 都不再二义，可以直接写，不需要 `Base1::` / `Base2::` 限定。`Base1` 和 `Base2` 通过隐藏的虚基偏移信息找到这同一份 `Base0`，所以通过 `static_cast<Base1&>(d)` 与 `static_cast<Base2&>(d)` 两条路径取得的 `var0` 是同一个对象（程序末尾用地址相等做了验证）。

为了同时验证“虚基类只构造一次”，程序给三个类都加了带参数的构造函数：

```cpp
class Base0 {
public:
    explicit Base0(int v = 0) : var0(v) { /* ... */ }
    int var0;
};

class Base1 : virtual public Base0 {
public:
    explicit Base1(int v = 1) : Base0(v), var1(v + 1) { /* ... */ }
    int var1;
};

class Base2 : virtual public Base0 {
public:
    explicit Base2(int v = 2) : Base0(v), var2(v + 2) { /* ... */ }
    int var2;
};

class Derived : public Base1, public Base2 {
public:
    explicit Derived(int v)
        : Base0(v), Base1(v), Base2(v), var(v + 3) { /* ... */ }
    int var;
};
```

构造规则：

- **最远派生类**（这里是 `Derived`）负责构造虚基类 `Base0`；`Base1`、`Base2` 初始化列表里的 `Base0(v)` 会被**忽略**。
- 构造顺序：虚基类 → 直接基类（按声明顺序）→ 派生类自己的成员 → 构造函数体。
- 如果最远派生类没有显式初始化虚基类，则调用虚基类的默认构造函数（所以虚基类通常要提供默认构造或带默认参数的构造）。

**运行结果**（`src/03_virtual_base_diamond`）：

```text
=== constructing Derived d(1) ===
Base0 ctor, var0=1
Base1 ctor, var1=2
Base2 ctor, var2=3
Derived ctor, var=4
sizeof(Derived)=40, sizeof(Base1)=16, sizeof(Base2)=16

=== direct access to the only Base0 ===
Member of Base0, var0=2
Member of Derived
d.var0=2, d.var1=3, d.var2=4, d.var=5
address of d.var0=0x61fe30

=== the virtual base is shared by both inheritance paths ===
&var0 via Base1=0x61fe30, via Base2=0x61fe30
same object? yes
```

结果说明：

- 只输出了一次 `Base0 ctor`，证明 `Base0` 只构造一次；`Base1`、`Base2` 的 `Base0(v)` 初始化被忽略，真正的 `var0=1` 来自 `Derived` 的 `Base0(v)`。
- `d.var0 = 2` 直接编译通过，`d.fun0()` 输出 `var0=2`。
- 通过 `Base1&` 和 `Base2&` 两条路径取得的 `var0` 地址完全相同，证明是同一份数据。
- `sizeof(Base1)=16`：虚继承后 `Base1` 不再内嵌 `Base0`，而是含一个隐藏的虚基偏移指针（GCC 下是 vptr，8 字节）+ `var1`（4 字节）+ 对齐；`sizeof(Derived)=40` 的布局见下一题。

### ④ 画出例 7-8 的对象存储结构（对比例 7-7 的双份 var0）

**题目**：画出例 7-8 的对象存储结构，并与例 7-7 的双份 `var0` 对比。

**答案**：

先看普通菱形继承（例 7-7）的布局（`src/04_object_layout` 实测，x86-64 GCC 8.1）：

```text
NDerived 对象（sizeof = 20）
偏移  内容                          说明
 0    NBase1::NBase0::var0 = 0      Base1 路径的一份 Base0
 4    NBase1::var1 = 1
 8    NBase2::NBase0::var0 = 0      Base2 路径的另一份 Base0
12    NBase2::var2 = 2
16    NDerived::var = 3

两份 var0 地址不同（&nd.NBase1::var0 != &nd.NBase2::var0），
修改一份不影响另一份。
```

再看虚基类版本（例 7-8）的布局：

```text
VDerived 对象（sizeof = 40）
偏移  内容                             说明
 0    VBase1 的 vptr                  指向虚表，表中含到虚基类的偏移
 8    VBase1::var1 = 1
12    （填充，对齐到 16）
16    VBase2 的 vptr                  指向虚表，表中含到虚基类的偏移
24    VBase2::var2 = 2
28    VDerived::var = 3
32    VBase0::var0 = 0                唯一的一份虚基类子对象，放在对象末尾
36    （填充，使 sizeof 对齐到 8）
```

关键对比：

| 项目 | 普通继承（例 7-7） | 虚基类（例 7-8） |
| --- | --- | --- |
| `Base0` 子对象份数 | 2 份 | 1 份 |
| `var0` 的偏移 | 0 和 8 | 32（唯一） |
| `sizeof(Derived)` | 20 | 40 |
| `d.var0` | 二义，编译失败 | 唯一，直接访问 |
| 每个中间基类的大小 | 8（内嵌 Base0） | 16（vptr + 成员 + 填充） |
| 额外开销 | 无 | 每个虚继承路径一个隐藏指针，对象更大 |

`sizeof(VDerived)=40` 比普通版本大，是因为虚继承要在 `Base1`、`Base2` 子对象中各放一个隐藏指针，还要把虚基类放到末尾并做对齐；这是“消除冗余、支持共享”的代价。实际工程中，虚继承应尽量少用，层次也不要太深。

**运行结果**（`src/04_object_layout`）：

```text
=== ordinary diamond ===
sizeof(NDerived)=20 (NBase0=4, NBase1=8, NBase2=8)
NBase1 subobject offset = 0
NBase2 subobject offset = 8
NBase1::var0 offset = 0
NBase2::var0 offset = 8
var1 offset = 4, var2 offset = 12, var offset = 16
two var0 copies? yes

=== virtual-base diamond ===
sizeof(VDerived)=40 (VBase0=4, VBase1=16, VBase2=16)
VBase1 subobject offset = 0
VBase2 subobject offset = 16
var1 offset = 8, var2 offset = 24, var offset = 28
shared var0 offset = 32
var0 reached via Base1 and Base2 is the same object? yes
```

注意：具体的偏移和 `sizeof` 依赖编译器、目标平台和 ABI。上面的数字是 MinGW-w64 g++ 8.1.0 / x86-64 的结果；换到 MSVC 或 32 位平台会不同。**不要在实际代码里依赖这些偏移**，这里只是为了观察布局。

## 挑战题（拓展）

### ⑤ 思考：虚基类为什么必须“第一级继承就声明 virtual”？

**题目**：思考虚基类为什么必须“第一级继承就声明 virtual”。

**答案**：

“第一级”指的是**直接继承共同基类的那一层**：如果 `Base1` 和 `Base2` 都要共享 `Base0`，就必须在

```cpp
class Base1 : virtual public Base0 { ... };
class Base2 : virtual public Base0 { ... };
```

这两条继承边上声明 `virtual`。原因可以从语言语义、对象布局和 ABI 三个角度理解。

**（1）`virtual` 修饰的是一条继承边，而不是“某个类”。** 虚继承的语义是：这条路径上的 `Base0` 不直接内嵌在 `Base1` 里，而是由最远派生类统一放置一份，`Base1` 通过隐藏的偏移信息去访问它。这个决定必须在声明 `Base1` 继承 `Base0` 时就做出，因为编译器要在**定义 `Base1` 的时候**就确定 `Base1` 的对象布局：是内嵌一个 `Base0`，还是只放一个指向虚基的指针/偏移。

**（2）普通继承一旦确定，后面无法“追溯修改”。** 假设写成：

```cpp
class Base1 : public Base0 { ... };      // 普通继承：Base1 内嵌一份 Base0
class Base2 : virtual public Base0 { ... };
class Derived : public Base1, public Base2 { ... };
```

此时 `Base1` 的布局里已经**物理内嵌**了一份 `Base0`。`Derived` 无法把 `Base1` 内部的那份 `Base0` “抽出来”与 `Base2` 的虚基 `Base0` 合并——那不是 `Derived` 能改变的，`Base1` 的类型布局已经固定。结果 `Derived` 里仍有两份 `Base0`，`d.var0` 依然二义。

本机另写测试程序验证这个“只让一条路径 virtual”的变体（`B1 : public B`、`B2 : virtual public B`、`D : public B1, public B2`）：先直接访问 `d.var0`，编译报错：

```text
error: request for member 'var0' is ambiguous
note: candidates are: 'int B::var0'
note:                 'int B::var0'
```

再分别给 `d.B1::var0` 和 `d.B2::var0` 赋值 1、2，程序输出：

```text
32
12
```

第一行是 `sizeof(D)`，第二行依次输出 `d.B1::var0` 和 `d.B2::var0`。两个值不同，证明仍有**两份独立的 `B` 子对象**：虚继承只覆盖了 `Base2` 那条路径。

**（3）在下层写 `virtual` 改变的是另一条关系。** 有人会想写：

```cpp
class Derived : virtual public Base1, public Base2 { ... };
```

这里的 `virtual` 修饰的是 `Derived` 继承 `Base1` 这条边，意思是“`Base1` 是 `Derived` 的虚基类”，它并不会把 `Base1` 内部已经内嵌的 `Base0` 变成虚基。方向错了：要共享的是 `Base0`，`virtual` 必须写在 `Base1/Base2` 继承 `Base0` 的边上。

**（4）所有路径必须一致。** 即使 `Base1` 和 `Base2` 都写 `virtual`，后续再派生时也要保持这条虚继承链；如果某个中间类又用普通继承引入 `Base0`，仍会产生额外副本。C++ 标准要求虚基类在**每条需要共享的继承路径**上都是 virtual；混用虚/非虚继承，得到的就是“一份虚基 + 若干份普通基”，二义性和冗余依旧存在。

**（5）ABI 与兼容性。** 虚继承会改变对象布局（增加隐藏指针、把虚基放到末尾、改变构造/析构规则），是 ABI 不兼容的改动。如果一个类已经作为普通继承发布，后来再改成虚继承，所有使用它的代码都必须重新编译，二进制接口也可能不兼容。因此必须在类层次设计之初，就在第一级继承时确定是否 virtual，并让所有相关路径保持一致。

**（6）构造规则也要求第一级明确。** 虚基类由**最远派生类**负责构造，中间类的 `Base0(...)` 初始化会被忽略。只有一开始就声明虚继承，编译器才能按“虚基类先构造、只构造一次”的规则生成代码；如果下层才改，构造顺序和责任类都会变化，容易造成初始化遗漏或重复。

**结论**：`virtual` 是继承边上的属性，必须在共同基类的**直接继承处**声明，且所有需要共享的路径都要声明；它决定了类的对象布局和构造规则，不能在下层“补声明”，也不能混用。设计多继承层次时，应在第一级就明确哪些基类需要共享。

### ⑥ 查资料：vbptr 虚基类表指针的内存布局是怎样的？

**题目**：查阅资料，说明 vbptr（虚基类表指针）的内存布局。

**答案**：

先说明：`vbptr` 是 **MSVC** 的实现术语；GCC/Clang 在 x86-64 上遵循 Itanium C++ ABI，用的是另一套机制（vptr + vtable 中的虚基偏移），并没有独立的 `vbptr`。两者目的相同：在运行期找到“共享的那一份虚基类子对象”。

**（1）MSVC 的 vbptr + vbtable：**

- 当一个类（或它的某个基类子对象）含有虚基类时，MSVC 会在该子对象中放一个隐藏的 **vbptr**（virtual base pointer），指向该类的**虚基类表**（vbtable）。
- vbtable 是一个整数数组，表项保存的是**从 vbptr 所在地址到某个虚基类子对象起始地址的字节偏移**（有符号）。因为不同派生类中虚基类的位置不同，同一份 vbtable 被不同派生类复用时，编译器会生成“调整后的”表项，或在派生类的 vbtable 中追加条目。
- 派生类的 vbtable 通常以基类的 vbtable 为基础扩展：前面保留基类的条目（可能经过调整），后面追加新虚基类的条目。这样，通过任意一层基类子对象的 vbptr，都能算出共享虚基类的真实地址。
- 布局示意（概念图，具体偏移依编译器版本/平台而定）：

```text
Derived 对象
+----------------------+
| vbptr  ------------->|---> vbtable:
|                      |      [0] 到 Base1 子对象/自身的偏移（实现相关）
| Derived 自己的成员    |      [1] 到虚基类 Base0 的偏移
| ...                  |      [2] ...
+----------------------+
| Base0（唯一一份）     |      // 通常放在对象末尾
+----------------------+
```

- 如果类同时有虚函数，MSVC 通常先放 vfptr（虚函数表指针），再放 vbptr；若没有虚函数，vbptr 往往位于子对象起始处。不同 MSVC 版本、不同优化选项可能调整顺序，**这些偏移不是标准规定的，不能写进可移植代码**。
- 某些涉及虚基类构造/析构的场景，MSVC 还会插入 `vtordisp` 字段，用于在构造/析构期间调整虚基偏移；这属于实现细节，普通代码不应依赖。

**（2）GCC/Clang（Itanium ABI）的做法：**

Itanium ABI 不叫 vbptr，而是：

- 含虚基类的子对象头部放一个 **vptr**（即使类没有虚函数，也可能需要它来存放虚基偏移；见下）；
- vptr 指向的 vtable 中，在 vptr 之前（负偏移处）存放**虚基偏移量**等元数据；
- 虚基类子对象通常放在**最远派生对象的末尾**；
- 在构造期间还会使用 VTT（virtual table table）和 construction vtable，保证各层子对象在构造/析构时能看到正确的虚基偏移。

本机用 `g++ -fdump-lang-class` 得到的布局（MinGW-w64 g++ 8.1.0，x86-64；节选，地址部分用 `...` 省略）：

```text
Class VDerived
   size=16 align=8
   base size=12 base align=8
VDerived (...) 0
    vptridx=0 vptr=((& VDerived::_ZTV8VDerived) + 24)
  VBase (...) 12 virtual
      vbaseoffset=-24

Class PDerived
   size=32 align=8
   base size=12 base align=8
PDerived (...) 0
    vptridx=0 vptr=((& PDerived::_ZTV8PDerived) + 24)
  PBase (...) 16 virtual
      vptridx=8 vbaseoffset=-24 vptr=((& PDerived::_ZTV8PDerived) + 64)
```

解读：

- `VDerived` 大小 16：偏移 0 是 vptr（8 字节），偏移 8 是 `y`（4 字节），偏移 12 是虚基类 `VBase`（4 字节）。`VBase ... 12 virtual` 表示虚基类在对象偏移 12；`vbaseoffset=-24` 表示“虚基偏移槽”位于 vptr 之前 24 字节处（vtable 中 vptr−24 的位置存着 12，即从 vptr 到虚基类的偏移）。
- 虽然 `VDerived` 没有虚函数，GCC 仍给它放了 vptr，因为需要这个偏移槽来定位虚基类。这一点和 MSVC 的 vbptr 作用类似，但结构不同：GCC 复用了 vtable 的负偏移区域，MSVC 用独立的 vbtable。
- `PDerived` 大小 32：偏移 0 是主 vptr，偏移 8 是 `y`，偏移 16 是虚基类 `PBase` 子对象（它自己又有一个 vptr），偏移 24 是 `PBase::x`。`PBase ... 16 virtual` 和 `vptridx=8` 表示 `PBase` 子对象使用次级 vtable 项，以便在作为 `PBase` 使用时也能正确计算虚基偏移。

**（3）本机运行验证**（`src/05_vbptr_layout`）：

```text
sizeof(Plain)=4, sizeof(VBase)=4, sizeof(VDerived)=16
sizeof(PBase)=16, sizeof(PDerived)=32

VDerived (virtual base, no virtual function):
  &vd=0x61fe30, &vd.y offset=8, &vd.vb offset=12
  first 8 bytes as pointer = 0x405808

PDerived (polymorphic, virtual base):
  &pd=0x61fe00, &pd.y offset=8, &pd.x offset=24
  first 8 bytes as pointer = 0x4057b8
```

`VDerived` 的前 8 字节确实是一个指向只读数据段（`0x405808`）的指针，与 dump 中的 vptr 对应；`vb` 位于偏移 12，说明虚基类被放在对象末尾。`PDerived` 中 `x`（虚基类 `PBase` 的成员）位于偏移 24，同样在对象末尾。

**（4）总结对比：**

| 项目 | MSVC | GCC/Clang（Itanium ABI） |
| --- | --- | --- |
| 隐藏指针名称 | vbptr | vptr（复用虚函数表指针） |
| 偏移信息存放 | 独立的 vbtable | vtable 的负偏移槽 / VTT |
| 虚基类位置 | 通常在对象末尾 | 通常在最远派生对象末尾 |
| 是否每个虚继承子对象都有 | 通常有 vbptr | 通常有 vptr（即使无虚函数；本机实测为有） |
| 标准保证 | 无，属于实现细节 | 无，属于实现细节 |

无论哪种实现，**对象布局、vbptr/vptr 的位置、vbtable 的表项都不是 C++ 标准规定的**。写代码时只能依赖“虚基类只有一份、可通过基类接口访问”这一语义，不能依赖具体偏移；跨编译器/跨平台传递二进制对象时，更要保证用同一编译器、同一 ABI、同一选项重新编译。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_scope_qualifier` | 基础题 ① | 对象/指针两种方式用 `Base2::` 访问 `fun()`，三个独立 `var` |
| `src/02_diamond_ambiguous_compile_error` | 基础题 ② | 故意编译失败：普通菱形继承下 `d.var0`/`d.fun0()` 二义 |
| `src/03_virtual_base_diamond` | 进阶题 ③ | 例 7-7 改虚基类，验证 `d.var0` 直接访问、`Base0` 只构造一次 |
| `src/04_object_layout` | 进阶题 ④ | 普通/虚基类两种布局的偏移与 `sizeof` 实测，支撑存储结构图 |
| `src/05_vbptr_layout` | 挑战题 ⑥ | vptr/vbptr 布局演示，配合 `-fdump-lang-class` 输出 |

`src/02...` 是故意展示编译错误的目录，内含 `说明.md` 记录真实报错，**不参与正常编译**；其余 4 个程序均编译运行通过。

## 编译与运行

```bash
cd src/03_virtual_base_diamond
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

查看 GCC 类布局（可选，不生成提交文件）：

```bash
cd src/05_vbptr_layout
g++ -std=c++17 -fdump-lang-class -c main.cpp -o dump.o
# 生成 main.cpp.001l.class，搜索 "Class VDerived" / "Class PDerived"
```

本次作业的 4 个正常程序均已在 MinGW-w64 g++ 8.1.0、`-std=c++17` 下编译通过并实际运行；README 中的输出、编译错误和类布局 dump 均为本机真实结果。全部内容使用 C++17 即可，没有依赖 C++20 特性。地址值和具体偏移随运行环境变化，`sizeof` 与偏移的**相对关系**才是本作业要观察的重点。

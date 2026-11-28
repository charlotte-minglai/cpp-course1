# 作业5（实验五）　类的继承

## 一、实验目的

1. 学习声明和使用类的继承关系，声明派生类；
2. 熟悉不同继承方式下对基类成员的访问控制；
3. 学习利用虚基类解决二义性问题。

## 二、实验环境

| 项目 | 配置 |
| --- | --- |
| 操作系统 | Windows 11（10.0.26200） |
| 编译器 | MinGW-w64 GCC 8.1.0（g++，`-std=c++11 -Wall -Wextra`） |
| 编辑器 | Visual Studio Code + C/C++ 扩展（`ms-vscode.cpptools`） |
| 源码编码 | UTF-8；编译时用 `-fexec-charset=GBK` 保证中文控制台输出正常 |
| 项目组织 | 每个题目一个目录，测试主函数放在 `main.cpp`；找错题另附 `错误分析.md` |

## 三、实验任务分解

本次实验按“课堂练习一（派生类的构造函数）→ 课堂练习二（多继承的构造函数）→ 编程练习（类的继承关系）”展开，共 5 个课堂练习和 3 个编程练习。

### 3.1 课堂练习一　派生类的构造函数

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 1 | [01_derived_constructor](src/01_derived_constructor) | Base/Derived 的默认构造与带参构造 |
| 2 | [02_base_without_constructor](src/02_base_without_constructor) | 问题1：基类不定义任何构造函数 |
| 3 | [03_base_parameterized_constructor](src/03_base_parameterized_constructor) | 问题2：基类只定义带参构造函数（含错误分析） |

设计要点：

- 派生类对象构造时，基类子对象一定先于派生类部分构造；派生类构造函数没有在初始化列表里指定基类构造时，编译器自动调用 `Base()`。
- `Derived(int i) { b = i; }` 只初始化了 `b`，基类部分仍由 `Base()` 初始化，所以 `a` 是 0 而不是 12；要让基类也收到 `i`，必须写 `Derived(int i) : Base(i) { b = i; }`。
- 基类没有用户声明的构造函数时，编译器生成隐式默认构造，但它不初始化内置类型成员，`int a` 的值是不确定的（本次运行是 16 和 15626144，不能依赖）。
- 基类只声明 `Base(int)` 时，编译器不再生成默认构造，`Derived()` 和 `Derived(int)` 都会报 `no matching function for call to 'Base::Base()'`；必须在初始化列表中显式传参。

### 3.2 课堂练习二　多继承的构造函数

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 4 | [04_multiple_inheritance](src/04_multiple_inheritance) | A、B 两个基类与派生类 C 的构造/析构顺序 |
| 5 | [05_constructor_order](src/05_constructor_order) | 多继承 + 内嵌对象时的 6 步构造顺序 |

设计要点：

- 构造顺序由基类的**声明顺序**决定：`class C : public B, public A` 先构造 B 再构造 A，与初始化列表里 `A(k+2), B(k-2)` 的书写顺序无关。GCC 的 `-Wreorder` 警告正是指这种不一致。
- 有内嵌对象时，顺序是“基类（按声明）→ 成员对象（按声明）→ 派生类构造函数体”；析构顺序完全相反。
- 多继承下同名成员用 `A::disp()`、`B::disp()` 限定，避免二义性。

### 3.3 编程练习　类的继承关系

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 6 | [06_exercise_7_5](src/06_exercise_7_5) | Shape → Rectangle / Circle，Rectangle → Square |
| 7 | [07_exercise_7_11](src/07_exercise_7_11) | 同名成员函数 fn1/fn2 与静态绑定 |
| 8 | [08_exercise_7_15](src/08_exercise_7_15) | 多继承指针经 `void*` 转换的问题（含错误分析） |

设计要点：

- `Square` 只写 `Square(double side) : Rectangle(side, side)`，面积计算复用 `Rectangle::getArea()`；`width`、`height` 声明为 `protected`，派生类才能通过基类构造函数设置。
- 7-11 的 `fn1`、`fn2` 不是虚函数，基类指针调用的是 `BaseClass` 版本，派生类同名函数只是“隐藏”基类版本；要让基类指针调用派生类版本，需要 `virtual`（下一讲内容）。
- 7-15 中 `Derived` 的布局是 `Base1` 在偏移 0、`Base2` 在偏移 4；`void*` 只保存起始地址，`static_cast<Base2*>(void*)` 不会做子对象偏移调整，所以 `pb->y` 读到的是 `x` 的字节。正确写法是 `Base2 *pb = pd;`，删除时 `delete pd;`。

## 四、运行结果（节选）

```text
d1: a=0,b=0
d2: a=0,b=12
```

```text
d1: a=16,b=0
d2: a=15626144,b=12
```

第二组是“基类不定义构造函数”时的实际输出：`a` 的值来自未初始化的栈内存，换一次运行可能不同。

```text
B Constructor
A Constructor
C Constructor
a=12
b=8
c=10
C Destructor
A Destructor
B Destructor
```

```text
constructing B2 2
constructing B1 1
constructing B3 *
constructing B1 3
constructing B2 4
constructing B3 *
```

```text
矩形(4 x 3)面积: 12.0000
圆(半径 2)面积: 12.5664
正方形(边长 5)面积: 25.0000
```

```text
通过派生类对象调用:
DerivedClass::fn1()
DerivedClass::fn2()
通过基类指针调用:
BaseClass::fn1()
BaseClass::fn2()
通过派生类指针调用:
DerivedClass::fn1()
DerivedClass::fn2()
```

```text
错误转换: pd->y=2, pb->y=1.4013e-45
正确转换: pd->y=2, pb->y=2
```

## 五、编译与运行

每个题目目录下只有一个 `main.cpp`，可直接编译：

```bash
g++ -std=c++11 -Wall -Wextra -fexec-charset=GBK main.cpp -o app.exe
./app.exe
```

`-fexec-charset=GBK` 用于让中文在 Windows 控制台正常显示。7-15 的错误示例只演示 `pb->y` 的错值，没有执行原程序的 `delete pb`（未定义行为，可能崩溃）；正确写法在同一个 `main.cpp` 的 `rightDemo()` 中。

## 六、实验总结

1. 派生类构造必须先构造基类；基类没有默认构造时，必须在初始化列表里显式调用带参构造。
2. 初始化列表的书写顺序不影响执行顺序：基类按声明顺序、成员按声明顺序，析构完全相反。
3. 隐式默认构造不会初始化内置类型成员，未初始化的值不能依赖。
4. 继承不等于多态；非虚同名函数是静态绑定/名字隐藏，多态需要 `virtual`。
5. 多继承指针转换要依靠编译器的向上转型，绕道 `void*` 会丢失子对象偏移；`delete` 必须用 `new` 返回的指针或带虚析构的基类指针。

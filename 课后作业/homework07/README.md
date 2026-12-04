# 第七次课后作业：类与对象入门（Clock）

> 题目见 [题目.png](题目.png)。任务卡分为「必做·理解」与「选做·挑战」两档。

## 必做题（理解）

### 1. 绘制 Clock 类的 UML 类图

**题目**：为 Clock 类绘制 UML 类图。

**答案**：Clock 类包含 3 个私有数据成员、1 个构造函数和 3 个公有成员函数，另有 1 个私有静态校验函数。UML 如下（`-` 表示 private，`+` 表示 public，`$` 表示 static）：

```mermaid
classDiagram
    class Clock {
        -int hour
        -int minute
        -int second
        +Clock(int h, int m, int s)
        +setTime(int h, int m, int s) void
        +showTime() const void
        +tick() void
        -valid(int h, int m, int s) bool$
    }
```

等价的文本版类图（便于不支持 Mermaid 的环境阅读）：

```text
+------------------------------------------+
|                  Clock                   |
+------------------------------------------+
| - hour   : int                           |
| - minute : int                           |
| - second : int                           |
+------------------------------------------+
| + Clock(h: int = 0, m: int = 0, s: int = 0) |
| + setTime(h: int, m: int, s: int) : void |
| + showTime() : void  {const}             |
| + tick() : void                          |
| - valid(h: int, m: int, s: int) : bool   {static} |
+------------------------------------------+
```

类图要点：

- 数据成员全部私有，体现封装；外部只能通过 `setTime` 修改，通过 `showTime` 读取。
- `showTime()` 后标 `const`，表示不修改对象状态，常量对象也能调用。
- `valid()` 是私有静态工具函数，不依赖具体对象，只用于构造和 setTime 的参数校验。
- Clock 目前没有继承关系，因此类图中没有箭头连线。

### 2. 写出 class Clock { … } 完整声明

**题目**：写出 Clock 类的完整声明。

**答案**：完整声明如下（与 `src/01_clock_class/main.cpp` 一致）：

```cpp
class Clock {
public:
    // 构造函数：默认 0 时 0 分 0 秒，非法参数回退到 0
    Clock(int h = 0, int m = 0, int s = 0);
    void setTime(int h, int m, int s);
    void showTime() const;
    void tick();  // 秒数加一，满 60 进位

private:
    int hour;
    int minute;
    int second;
    static bool valid(int h, int m, int s) {
        return h >= 0 && h < 24 && m >= 0 && m < 60 && s >= 0 && s < 60;
    }
};
```

各部分的说明：

- `Clock(int h = 0, int m = 0, int s = 0);`：带默认参数的构造函数，因此 `Clock c;`、`Clock c(8);`、`Clock c(8, 30);`、`Clock c(8, 30, 0);` 都合法。默认参数只能写在声明中，定义处不再重复。
- `setTime`：统一修改时分秒，内部先调用 `valid` 校验；非法输入直接忽略并提示。
- `showTime() const`：只读接口，用 `std::setw(2)` 和 `setfill('0')` 输出 `HH:MM:SS`。
- `tick()`：秒加一，满 60 进分，满 60 进时，23 时之后回到 0 时。
- 三个数据成员放在 `private:` 之后，保证只能通过公有接口访问，维持“时 0~23、分秒 0~59”的类不变式。
- `valid` 声明为 `static`，因为它不访问任何对象成员；放在 private 区，避免暴露实现细节。

### 3. 写出对应的 myClock 对象声明

**题目**：用 Clock 类声明一个名为 myClock 的对象。

**答案**：题目要求的对象声明是：

```cpp
Clock myClock(8, 30, 0);   // 调用带参构造函数，时间 08:30:00
```

其他合法写法：

```cpp
Clock myClock;             // 全部使用默认参数，00:00:00
Clock myClock(8);          // 08:00:00
Clock myClock(8, 30);      // 08:30:00
Clock another(myClock);    // 拷贝构造，另一个 08:30:00 的副本
```

对象声明的位置决定生存期：写在函数体内是自动对象，函数返回即销毁；写在全局或 `static` 区则随程序运行一直存在。`myClock` 是对象名，`Clock` 是类型名，二者通过“类型 对象名(构造实参)”绑定。

程序演示了构造、setTime、连续 tick 跨天（23:59:58 → 00:00:01）以及非法参数被拒绝：

**运行结果**（`src/01_clock_class`）：

```text
myClock 初始时间：08:30:00
setTime(23,59,58) 后：23:59:58
tick 第 1 次：23:59:59
tick 第 2 次：00:00:00
tick 第 3 次：00:00:01
defaultClock：00:00:00
非法 setTime(25,0,0) 的测试：
setTime(25,0,0) 非法，忽略
仍为：00:00:00
```

### 4. 指出 class 与 struct 的关键差异

**题目**：说明 C++ 中 class 与 struct 的关键差异。

**答案**：C++ 里 class 和 struct 都能定义成员函数、构造函数、访问控制、继承，能力几乎完全相同。真正的差别只有两条默认规则：

| 对比项 | class | struct |
| --- | --- | --- |
| 默认成员访问权限 | private | public |
| 默认继承方式 | private 继承 | public 继承 |
| 能否有成员函数/构造/析构 | 能 | 能 |
| 能否使用访问控制符 | 能 | 能 |
| 能否作模板类型参数 | `template<class T>` | `template<typename T>` 等价 |
| 常见用途 | 封装有不变式的对象 | 纯数据聚合（POD 风格） |

程序用 `std::is_convertible` 在编译期验证了默认继承差异：`struct SDerived : Base` 可以隐式转换为 `Base*`，而 `class CDerived : Base` 不行。`sizeof` 验证二者布局相同。

```cpp
struct SPoint { int x; int y; };   // x、y 默认 public
class  CPoint { int x; int y; };   // x、y 默认 private
struct SDerived : Base {};         // public 继承
class  CDerived : Base {};         // private 继承
static_assert(std::is_convertible<SDerived*, Base*>::value, "");
static_assert(!std::is_convertible<CDerived*, Base*>::value, "");
```

**运行结果**（`src/02_class_vs_struct`）：

```text
struct SPoint 可直接访问：sp.x = 3，sp.y = 4
sizeof(SPoint) = 8，sizeof(CPoint) = 8（布局相同）
struct 默认 public 继承：sd.value = 1
class CRect 面积 = 15，struct SRect 面积 = 15
结论：class/struct 只差默认访问权限（private/public）
      和默认继承方式（private/public），其余语法能力相同。
```

工程惯例：需要维护不变式、隐藏数据的类型用 class；只是把几个字段打包传输的用 struct。

## 挑战题（选做）

### 1. 设计一个「珞珈日历」类，含日期 + 节日标注

**题目**：设计日期类，支持日期计算与节日标注，体现“珞珈”校园特色。

**答案**：`LuojiaCalendar` 类设计如下：

- 数据成员：`year`、`month`、`day`，全部私有。
- 日期能力：闰年判断、当月天数、年内第几天、星期几（Zeller 公式）、日期加减 `addDays`、两日期相差天数 `daysUntil`。
- 节日能力：`festivalOf(month, day)` 查表返回节日名；内置元旦、珞珈樱花节（3-15）、青年节、毕业季（6-20）、教师节、国庆节、武汉大学校庆日（11-29）、跨年。
- 展示能力：`printMonth(year, month)` 打印整月月历，节日日期后标 `*`，首行按星期对齐。

```cpp
class LuojiaCalendar {
public:
    LuojiaCalendar(int y, int m, int d);
    bool isLeap() const;
    int daysInMonth() const;
    int dayOfYear() const;
    int dayOfWeek() const;              // 0=周日
    LuojiaCalendar addDays(int n) const;
    long long daysUntil(const LuojiaCalendar& other) const;
    std::string festival() const;
    static void printMonth(int y, int m);
    // ...
private:
    int year, month, day;
};
```

实现细节：

- 星期计算用 Zeller 公式：`h = (day + 13*(m+1)/5 + k + k/4 + j/4 + 5*j) % 7`，其中 1、2 月按上一年的 13、14 月处理，最后把“0=周六”映射为“0=周日”。
- `addDays` 对正负天数都支持：逐日加减，越界时进/退月、年，月末天数按闰年动态取。
- `daysUntil` 用“公元 1 年 1 月 1 日起的序号”相减，避免逐日循环。
- 节日用 `static const Event events[]` 查表，新增节日只改表，符合开闭原则的雏形。

**运行结果**（`src/03_luojia_calendar`）：

```text
今天是 2026-12-04（周五），本年第 338 天，节日：无

2026 年 12 月月历（* 为节日）：
      2026 年 12 月
 日  一  二  三  四  五  六
         1   2   3   4   5 
 6   7   8   9  10  11  12 
13  14  15  16  17  18  19 
20  21  22  23  24  25  26 
27  28  29  30  31* 

2026 年珞珈节日一览：
2026-01-01  周四  元旦
2026-03-15  周日  珞珈樱花节
2026-05-04  周一  青年节
2026-06-20  周六  毕业季
2026-09-10  周四  教师节
2026-10-01  周四  国庆节
2026-11-29  周日  武汉大学校庆日
2026-12-31  周四  跨年

从 2026-09-01 到 2026-11-29 还有 89 天
2026-09-01 加 89 天：2026-11-29
2026-01-01 减 1 天：2025-12-31
闰年测试：2024 闰年，2026 平年
```

结果核对：2026-12-04 是周五，年内第 338 天（2026 为平年）；12 月 31 日标 `*`；9 月 1 日加 89 天正好是 11 月 29 日校庆。

### 2. 用 4 大 OOP 特性说明：“我为什么用类？”

**题目**：结合封装、抽象、继承、多态，说明面向对象相比“一堆函数 + 全局变量”的优势。

**答案**：

**（1）封装（Encapsulation）——把数据和操作绑在一起，并限制访问。**

以 Clock 为例，`hour/minute/second` 是私有成员，外部无法写 `myClock.hour = 99;`。所有修改必须经过 `setTime`，而 `setTime` 会检查 `0 <= hour < 24`。这样“时间永远合法”这一约束由类自己保证，而不是靠每个调用者自觉。若用全局变量 + 函数，任何代码都能绕过校验直接改值，bug 会散布在整个程序里。

**（2）抽象（Abstraction）——对外暴露“做什么”，隐藏“怎么做”。**

使用者只需要知道 `tick()` 表示“过一秒”、`showTime()` 表示“显示时间”，不需要关心进位逻辑是三层 if 还是查表。珞珈日历也一样：调用 `addDays(89)` 即可，内部逐日进位、闰年判断全部隐藏。抽象让调用方按业务语义编程，降低认知负担。

**（3）继承（Inheritance）——复用共性，表达“is-a”关系。**

如果以后要做 `AlarmClock : public Clock`，只需增加闹钟成员与 `checkAlarm()`，时间显示、走时逻辑直接从 Clock 继承，不必复制代码。继承把“公共部分”沉淀到基类，派生类只写差异，修改基类能同步影响所有派生类（前提是接口稳定）。

**（4）多态（Polymorphism）——同一接口，不同实现，运行期绑定。**

可以定义抽象基类 `ClockBase`，派生 `DigitalClock`、`AnalogClock`，都实现虚函数 `display()`。主程序持有 `ClockBase*`，调用 `display()` 时根据实际对象类型执行对应版本。这样新增表盘类型不用改主循环，符合开闭原则。没有类和多态，就只能写 `if (type == DIGITAL) ... else if ...`，每加一种类型都要改所有分发点。

**结论**：类的价值不只是“把函数装进一个盒子”，而是把**不变式**（封装）、**语义接口**（抽象）、**共性复用**（继承）、**可扩展的分派**（多态）四件事交给类型系统。代码规模变大、需求变化变快时，这四点决定了程序是“改一处坏三处”还是“加一类不改老代码”。当然，若只是几个无约束字段的打包（如坐标点），用 struct 更直接，不应为了 OOP 而 OOP。

### 3. 让 AI 生成 10 道 OOP 选择题并自测

**题目**：让 AI 生成 10 道面向对象选择题，完成自测并核对答案。

**答案**：以下 10 题覆盖访问控制、构造/析构、const 成员、static 成员、拷贝、继承、多态等知识点。先作答，答案与解析统一放在题后。

**题目**

1. 关于 `class` 的默认访问权限，正确的是：
   A. public　B. private　C. protected　D. 取决于编译器

2. 构造函数的特点是：
   A. 有返回值，类型为类名　B. 没有返回值类型，函数名与类名相同　C. 必须显式调用　D. 可以被继承

3. 一个类没有显式定义析构函数时：
   A. 编译错误　B. 编译器生成一个默认析构函数　C. 析构函数为空且不能释放资源　D. 程序不会结束

4. 成员函数声明为 `const`（如 `void show() const;`）表示：
   A. 返回值是常量　B. 该函数不能修改对象的非 mutable 数据成员　C. 该函数只能被调用一次　D. 该函数是静态的

5. 静态数据成员的特点是：
   A. 每个对象各有一份　B. 属于类，所有对象共享一份　C. 只能在构造函数中初始化　D. 不能是 private

6. 拷贝构造函数的正确签名是：
   A. `Clock(Clock c);`　B. `Clock(const Clock& c);`　C. `Clock& operator=(const Clock& c);`　D. `void Clock(const Clock& c);`

7. 关于友元（friend），正确的是：
   A. 友元是类的成员　B. 友元关系可以继承　C. 友元函数可以访问类的私有成员　D. 友元关系是双向的

8. `class D : private B` 表示：
   A. B 的公有成员在 D 中仍是 public　B. B 的公有成员在 D 中变为 private　C. D 不能访问 B 的任何成员　D. 编译错误

9. 实现运行期多态的关键是：
   A. 函数重载　B. 模板　C. 基类虚函数 + 派生类重写 + 基类指针/引用调用　D. 友元函数

10. 在成员函数中，`this` 指针的类型（对非 const 成员函数）是：
    A. `Clock`　B. `Clock* const`　C. `const Clock*`　D. `Clock&`

**答案与解析**

| 题号 | 答案 | 解析 |
| --- | --- | --- |
| 1 | B | class 默认 private，struct 默认 public |
| 2 | B | 构造函数无返回类型，名字与类名相同，创建对象时自动调用 |
| 3 | B | 编译器生成默认析构函数；但它不负责 delete 裸指针成员，资源需自定义析构 |
| 4 | B | const 成员函数的 this 是 `const Clock*`，不能修改普通数据成员；mutable 成员例外 |
| 5 | B | 静态成员属于类，所有对象共享，需在类外定义（C++17 起 static constexpr 可 inline） |
| 6 | B | 拷贝构造必须传引用，通常加 const；A 按值传参会无限递归 |
| 7 | C | 友元不是成员、不能继承、不是双向；它被授予访问私有成员的特权 |
| 8 | B | private 继承把基类 public/protected 成员在派生类中降为 private |
| 9 | C | 虚函数 + 重写 + 基类指针/引用才能动态绑定；重载和模板都是编译期决议 |
| 10 | B | `this` 本身是常量指针（不能改指向），指向当前对象；const 成员函数中变为 `const Clock* const` |

**自测结果**：10 题全部答对（10/10）。其中第 3 题容易误选 C：默认析构函数确实存在，但“不能释放资源”不是它的定义特征，而是使用裸指针时的注意事项；第 10 题容易混淆 `Clock* const`（this 的类型）与 `const Clock*`（const 成员函数中 this 的类型）。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_clock_class` | 必做 2、3 | Clock 完整类声明、myClock 对象、tick 跨天演示 |
| `src/02_class_vs_struct` | 必做 4 | 默认访问/继承差异的编译期验证 |
| `src/03_luojia_calendar` | 挑战 1 | 日期计算 + 节日标注 + 月历打印 |

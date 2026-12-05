# 作业6（实验六）　多态性

## 一、实验目的

1. 学习使用运算符重载的方法；
2. 掌握使用虚函数实现动态多态性。

## 二、实验环境

| 项目 | 配置 |
| --- | --- |
| 操作系统 | Windows 11（10.0.26200） |
| 编译器 | MinGW-w64 GCC 8.1.0（g++，`-std=c++11 -Wall -Wextra`） |
| 编辑器 | Visual Studio Code + C/C++ 扩展（`ms-vscode.cpptools`） |
| 源码编码 | UTF-8；编译时用 `-fexec-charset=GBK` 保证中文控制台输出正常 |
| 项目组织 | 每个题目一个目录；多文件题目把类声明 `.h`、类实现 `.cpp`、测试 `main.cpp` 分开 |

## 三、实验任务分解

本次实验按“课堂练习一（运算符重载与变步长梯形积分）→ 课堂练习二（银行账户管理程序的多态改造）→ 编程练习（抽象类与运算符重载）”展开，共 2 个课堂练习程序和 2 个编程练习。

### 3.1 课堂练习一　变步长梯形积分（例 8-7）

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 1 | [01_trapz_integration](src/01_trapz_integration) | 抽象类 `Function` / `Integration`，`Trapz` 用变步长梯形法求定积分 |

设计要点：

- `Function` 把“被积函数”抽象成可调用对象，纯虚函数 `operator()(double) const` 在 `MyFunction` 中覆盖为 `ln(1+x)/(1+x²)`；`Integration` 把“积分算法”也抽象成可调用对象，纯虚函数为 `operator()(a, b, eps)`。
- `Trapz` 通过 `const Function &f` 持有被积函数，构造时绑定实际对象。积分过程中 `f(x)` 经引用调用虚函数，运行时才决定执行 `MyFunction::operator()`，这是动态多态。
- 变步长梯形递推公式为 `T2n = (Tn + h·Σf(a+(k+0.5)h)) / 2`，每轮把区间数 `n` 加倍、步长 `h` 减半，直到 `|T2n − Tn| < eps`。本题 `eps = 10⁻⁷`，共细分 12 次，`n` 最终为 2048。
- 三个文件：`Trapzint.h`（类定义）、`Trapzint.cpp`（类实现）、`intmain.cpp`（主函数）。

### 3.2 课堂练习二　银行账户管理程序的多态改造（例 8-8）

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 2 | [02_bank_account_polymorphism](src/02_bank_account_polymorphism) | `Account` 抽象基类，派生出 `SavingsAccount`、`CreditAccount`，用基类指针数组统一处理 |

| 文件 | 作用 |
| --- | --- |
| `date.h` / `date.cpp` | 日期类，重载 `operator-` 计算两个日期相差的天数 |
| `accumulator.h` | 按日累加器，记录余额（或欠款）随天数变化的累计值 |
| `account.h` / `account.cpp` | 抽象账户基类：余额、账号、总金额，`record` / `error` 供派生类使用 |
| `savingsaccount.h` / `.cpp` | 储蓄账户：按年利率计息，每年 1 月结算一次 |
| `creditaccount.h` / `.cpp` | 信用账户：可透支、按日计息、每年交年费 |
| `main.cpp` | 主函数（课件中名为 `8_8.cpp`），命令式交互 |

设计要点：

- `Account` 的 `deposit`、`withdraw`、`settle` 都是纯虚函数，因此 `Account` 是抽象类，不能创建对象；`show` 是普通虚函数，基类给出默认实现，`CreditAccount` 覆盖它并追加可用额度。
- 基类构造函数、`record`、`error` 声明为 `protected`，只供派生类使用，账户余额和账号仍然是 `private`，外部只能通过公有接口操作。
- `SavingsAccount` 用 `Accumulator` 记录“余额×天数”的累计值，每次存取款后调用 `acc.change(date, getBalance())`；每年 1 月按 `累计值 × 年利率 ÷ 全年天数` 计息。
- `CreditAccount` 用 `Accumulator` 记录欠款（正值），按日利率计息；透支超过信用额度时报错；每年 1 月扣年费。利息对账户是支出，要记入负值。
- 主函数建立 `Account *accounts[] = {&sa1, &sa2, &ca}`，循环中通过 `accounts[index]->deposit(...)`、`accounts[i]->settle(...)`、`accounts[i]->show()` 调用，实际执行哪个版本由运行期对象类型决定。

### 3.3 编程练习　抽象类与运算符重载

| 题目 | 目录 | 内容 |
| --- | --- | --- |
| 3 | [03_exercise_8_6](src/03_exercise_8_6) | 抽象类 `Shape`，派生 `Rectangle`、`Circle`，实现 `getArea()`、`getPerim()` |
| 4 | [04_exercise_8_7](src/04_exercise_8_7) | 为 `Point` 重载 `++`、`--` 的前缀和后缀形式 |

设计要点：

- 8-6 中 `getArea`、`getPerim` 在 `Shape` 里声明为纯虚函数，`Rectangle`、`Circle` 分别覆盖；`Shape` 还要有虚析构函数，保证通过基类指针删除派生类对象时能正确析构。
- 具体对象调用时按静态类型选择版本；把 `Rectangle`、`Circle` 的地址放进 `Shape*` 数组后，`shapes[i]->getArea()` 仍然调用各自的版本，这才是动态多态。
- 8-7 中前置 `++` 返回 `Point&`：先自增，再返回对象本身；后缀 `++` 带一个无用的 `int` 形参以区分，先保存旧值，再自增，最后按值返回旧值。`--` 同理。测试程序中 `r = ++q` 与 `s = q++` 的差别正体现了两种返回方式。

## 四、运行结果（节选）

```text
TRAPZ Int: 0.5548952
```

```text
2008-11-1       #S3755217 created
2008-11-1       #02342342 created
2008-11-1       #C5392394 created
(d)deposit (w)withdraw (s)show (c)change day (n)next month (e)exit
...
2008-12-1       #C5392394       -16     -2016   interest
...
2009-1-1        #S3755217       17.77   10517.8 interest
2009-1-1        #02342342       15.16   10015.2 interest
2009-1-1        #C5392394       -50     -50     annual fee
2009-1-1        Total: 20482.9  command> s
[0] S3755217    Balance: 10517.8
[1] 02342342    Balance: 10015.2
[2] C5392394    Balance: -50    Available credit:9950
```

```text
通过具体对象调用：
矩形(4 x 3): 面积=12.0000 周长=14.0000
圆(半径 2): 面积=12.5664 周长=12.5664
通过 Shape 基类指针调用（动态绑定）：
shapes[0]: 面积=12.0000 周长=14.0000
shapes[1]: 面积=12.5664 周长=12.5664
```

```text
初始 p = (3, 4)
++p 的返回值 = (4, 5)，之后 p = (4, 5)
p++ 的返回值 = (4, 5)，之后 p = (5, 6)
--p 的返回值 = (4, 5)，之后 p = (4, 5)
p-- 的返回值 = (4, 5)，之后 p = (3, 4)
q = (2, 2)，r = ++q = (2, 2)（前缀：q 与 r 相同）
q = (3, 3)，s = q++ = (2, 2)（后缀：s 为旧值）
```

## 五、编译与运行

多文件题目（01、02）在同一目录下把所有 `.cpp` 一起编译：

```bash
cd src/02_bank_account_polymorphism
g++ -std=c++11 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

单文件题目（03、04）直接编译 `main.cpp`。`-fexec-charset=GBK` 用于让中文在 Windows 控制台正常显示。

银行账户程序是命令式交互：

| 命令 | 含义 |
| --- | --- |
| `d 账户号 金额 说明` | 存款 |
| `w 账户号 金额 说明` | 取款 |
| `s` | 显示各账户信息 |
| `c 日` | 把日期改为本月第几日（不能倒退） |
| `n` | 进入下个月并结算所有账户 |
| `e` | 退出 |

本次测试依次输入 `c 5`、`d 0 5000 salary`、`c 15`、`w 2 2000 buy a cell`、`c 25`、`d 1 10000 sell stock 0323`、`n`、`d 2 2016 repay the credit`、`c 5`、`d 0 5500 salary`、`n`、`s`、`e`，输出与课件一致。

## 六、实验总结

1. 运算符重载让对象可以像函数一样使用。`Function`、`Integration` 重载 `operator()` 后，被积函数和积分算法都成了可调用对象，`Trapz` 只依赖抽象接口，不需要知道具体函数是什么，算法和被积函数彻底解耦。
2. 动态多态的三个条件是“继承 + 虚函数 + 基类指针/引用调用”。`Trapz` 中的 `f(x)`、银行程序中的 `accounts[i]->settle()`、`shapes[i]->getArea()` 都满足这三点，因此运行期才会绑定到派生类版本；如果去掉 `virtual`，就会按静态类型调用基类版本。
3. 纯虚函数使类成为抽象类。`Function`、`Integration`、`Account`、`Shape` 都不能直接实例化，它们只规定“必须提供什么接口”，把实现留给派生类。这是面向接口编程的基础。
4. 基类析构函数应当声明为 `virtual`。银行程序和图形程序都可能通过基类指针管理派生类对象，虚析构保证 `delete` 时先执行派生类析构再执行基类析构，避免资源泄漏。
5. 访问控制要配合继承设计。`Account` 的 `record`、`error` 和构造函数设为 `protected`，派生类能复用记账逻辑，外部却不能绕过 `deposit`/`withdraw` 直接改余额，封装没有被破坏。
6. 前置和后缀自增的语义不同：前置先改再返回引用，后缀先保存旧值再改、按值返回旧值。后缀的 `int` 形参只是区分重载的标记，调用时由编译器自动补 0，程序里不要使用它。
7. 数值算法要给出停止条件。变步长梯形法用 `|T2n − Tn| < eps` 判断收敛，本题 12 次细分、`n = 2048` 时达到 `10⁻⁷` 精度，结果为 0.5548952；如果只固定细分次数，就无法兼顾精度和效率。
8. 调试银行程序时发现，信用账户的利息必须记为负值，否则余额方向会反；对照课件的逐行输出（−16、−2016、−50、20482.9）能快速定位这类符号错误。多文件程序要记得把所有 `.cpp` 一起编译，只编译 `main.cpp` 会在链接阶段报 `undefined reference`。

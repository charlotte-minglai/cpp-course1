# 第 16 次课后作业：SavingsAccount 综合实践

> 题目见 [题目.png](题目.png)。

本次作业以教材的储蓄账户 `SavingsAccount` 为主线，串起静态数据成员、静态成员函数、
常成员函数、头文件卫士、金额舍入和结息顺序；挑战题把它改造成支持透支的信用卡账户，
并用 `Date` 类替换 `int` 日期，最后复盘本章知识在代码中的落点。

## 基础题（必会）

### 1. `SavingsAccount` 类中 `total` 的类型与初始化位置

**题目**：说明 `total` 是什么类型、在哪里初始化。

**答案**：`total` 是**静态数据成员**，类型为 `double`，代表所有账户的总金额：

```cpp
// account.h
class SavingsAccount {
public:
    SavingsAccount(int date, int id, double rate);
    void deposit(int date, double amount);
    static double getTotal();
private:
    static double total;      // 类内只是声明，不分配存储
};

// account.cpp（文件作用域，类外）
double SavingsAccount::total = 0.0;   // 定义 + 初始化，全程序仅此一份
```

要点：

- **声明在类内，定义在类外**：类内的 `static double total;` 只是声明；
  静态数据成员不属于任何对象，必须在某个 `.cpp` 中**恰好定义一次**并分配存储。
- **定义时不再写 `static`**，但要写类名限定 `SavingsAccount::total`。
- **初始化位置**：在 `account.cpp` 文件作用域、任何函数之外初始化。
  静态存储期对象在 `main` 之前完成初始化，这里显式初始化为 `0.0`。
- 不能写在构造函数初始化列表里：静态成员不属于某个对象，构造每个对象都初始化一次是错的。
- C++17 起可用 `inline static double total = 0.0;` 在类内直接定义，无需类外定义；
  本作业按教材写法使用类外定义，兼容 C++17 之前的规则。

### 2. `getTotal` 是普通成员函数还是静态成员函数？

**题目**：判断 `getTotal` 的类别并说明理由。

**答案**：`getTotal` 是**静态成员函数**：

```cpp
static double getTotal() { return total; }
```

理由：

1. 它只访问静态数据成员 `total`，不需要任何具体对象的 `id/balance/rate`；
2. 调用方式为 `SavingsAccount::getTotal()`，不需要先创建对象；
3. 静态成员函数没有隐含的 `this` 指针，因此**不能**声明为 `const`
   （末尾 const 修饰的是 `this` 指向的对象，而静态函数没有 `this`）；
4. 它不能直接访问非静态成员，除非通过对象/引用/指针显式访问。

如果写成普通成员函数，调用就必须先有对象（`sa0.getTotal()`），语义上把“全类共享的总金额”
错误地绑定到某个账户，也不方便在没有账户时查询总额。因此设计为 `static`。

### 3. `getBalance` / `accumulate` 后为何加 `const`？

**题目**：解释这两个成员函数声明为 const 的原因。

**答案**：因为它们**只读、不修改对象状态**：

```cpp
double getBalance() const { return balance; }

double accumulate(int date) const {
    return accumulation + balance * (date - lastDate);   // 只读三个成员
}
```

加 `const` 的好处：

1. **语义正确**：查询余额、计算累计余额不会改变账户，const 是对调用者的承诺；
2. **常对象/常引用可调用**：例如 `const SavingsAccount&` 参数或 `const` 账户对象，
   只能调用 const 成员函数；不加 const 就连余额都查不了；
3. **编译器强制检查**：函数体内若误写成员，编译器立即报错，防止查询接口偷偷修改状态；
4. **便于组合**：`show() const` 内部可以安全调用 `getBalance() const`；
   非 const 的 `record()` 也可以调用 const 的 `accumulate()`，const 函数能被所有对象调用；
5. **接口自文档化**：看到 const 就知道无副作用，符合“命令/查询分离”。

对照：`deposit`、`withdraw`、`settle`、`record` 会改变余额/累计值，不能加 const；
`getRate`、`getId`、`show` 同样只读，也应加 const。`settle` 虽然内部调用 const 的
`accumulate`，但它自身会修改 `balance/accumulation/lastDate`，所以必须是非 const。

### 4. `account.h` 中 `#ifndef __ACCOUNT_H__` 的作用

**题目**：说明该头文件卫士的作用。

**答案**：

```cpp
#ifndef __ACCOUNT_H__
#define __ACCOUNT_H__
// 类定义、函数声明
#endif
```

作用：保证 `account.h` 在**同一个翻译单元**中只被展开一次，防止：

- `account.h` 被 `main.cpp` 和 `account.cpp` 分别包含是正常的（不同翻译单元）；
- 但同一个 `.cpp` 若通过多条路径重复包含 `account.h`（例如 `main.cpp` 同时包含
  `account.h` 和另一个也包含 `account.h` 的头文件），类 `SavingsAccount` 会被重复定义，
  编译器报 `redefinition of 'class SavingsAccount'`；
- 头文件互相包含时避免无限递归展开。

原理：第一次包含时 `__ACCOUNT_H__` 未定义，进入文件体并定义宏；后续包含时宏已存在，
整个文件体被跳过。

补充：`__ACCOUNT_H__` 以下划线开头、后接大写字母，属于标准保留标识符，
严格来说应改成 `ACCOUNT_H_` 或 `PROJECT_ACCOUNT_H_`；教材沿用旧写法，本作业按任务卡保留。
头文件卫士只解决“重复包含”，不能解决头文件里定义普通函数导致的跨翻译单元多重定义。

## 进阶题（熟练）

### 5. `account.cpp` 中为何用 `SavingsAccount::total` 而非 `total`？

**题目**：解释静态成员类外定义必须加类名限定的原因。

**答案**：因为类外定义处在**命名空间作用域**，而 `total` 这个名字属于
`SavingsAccount` 的**类作用域**；在类外直接写 `total` 编译器看不到这个成员声明。

```cpp
double SavingsAccount::total = 0.0;   // 正确：定义类的静态成员
// double total = 0.0;                // 错误：定义了一个新的全局变量
```

若写成 `double total = 0.0;`：

- 它定义的是一个新的全局变量 `::total`，与类内的静态成员无关；
- 类内声明的 `SavingsAccount::total` 仍然**没有被定义**，一旦 `getTotal()` 或
  `record()` 使用它，链接器会报 `undefined reference to SavingsAccount::total`；
- 如果其他文件也有全局 `total`，还会产生重名/多重定义问题。

这与成员函数类外定义必须写 `void SavingsAccount::deposit(int date, double amount)` 是同一个道理：
`类名::` 把名字放回类作用域，告诉编译器“这是那个类的成员”。
定义静态成员时**不再重复写 `static`**，`static` 只出现在类内声明中。

### 6. `record` 中 `amount = floor(amount * 100 + 0.5) / 100` 的目的

**题目**：说明这行金额处理的意图。

**答案**：

```cpp
amount = std::floor(amount * 100.0 + 0.5) / 100.0;
```

目的是**把金额四舍五入到“分”（两位小数）**，避免浮点误差累积：

1. `amount * 100.0`：把“元”换算成“分”，小数点右移两位；
2. `+ 0.5` 后 `floor`：实现“四舍五入”。例如 `6.784 * 100 = 678.4`，
   加 0.5 得 678.9，`floor` 得 678，再除以 100 得 6.78；`6.785` 则进位到 6.79；
3. `/ 100.0`：把分换回元，得到最多两位小数的金额；
4. 银行账目以分为最小单位，若不处理，利息 `6.780000000000001` 这类二进制浮点误差
   会进入 `balance` 和 `total`，多次存取后误差累积，显示和对账都不干净。

注意：

- 该写法对正数正确；对负数，`floor(-x + 0.5)` 的舍入方向与正数不完全对称
  （例如 -0.005 会被舍成 0），若账目允许负金额，更稳妥的是 `std::round(amount * 100) / 100`
  或直接用整数“分”存储；
- 舍入只影响记账金额，`accumulate` 里的“元·日”仍按舍入后的 `balance` 计算，
  所以余额与利息口径一致；
- `total` 也必须用舍入后的 `amount` 累加，否则总账与各账户余额对不上。

### 7. `settle` 为何先 `accumulate(date)` 再 `record`？

**题目**：解释结息函数中的调用顺序。

**答案**：`settle` 的核心是“用**上一交易日至结息日**的余额历史算利息”，
而 `record` 会改写 `lastDate` 和 `accumulation`，所以顺序不能反：

```cpp
void SavingsAccount::settle(int date) {
    double interest = accumulate(date) * rate / 365.0;  // ① 先用旧周期算利息
    if (interest != 0.0)
        record(date, interest);                          // ② 再记账
    accumulation = 0.0;                                  // ③ 开启新周期
}
```

- `accumulate(date)` 依赖 `lastDate`（上次交易日）和 `accumulation`（此前累计的元·日），
  它把 `[lastDate, date]` 这段区间的每日余额累加起来；
- `record(date, amount)` 内部第一件事就是 `accumulation = accumulate(date); lastDate = date;`
  然后更新 `balance/total`；
- 若先 `record`，`lastDate` 已被改成 `date`，再调用 `accumulate(date)` 时区间长度变成 0，
  只能得到当前累计值，利息会算错甚至为 0；
- 先算利息还有一层含义：利息本身要作为一笔金额记入账户，`record` 会用这笔利息更新
  `balance` 和 `total`，并保留“截至结息日的累计余额”；
- 最后 `accumulation = 0.0` 是因为利息已结清，新的计息周期从 `date` 重新开始累计。
  注意 `record` 已把 `accumulation` 设为 `accumulate(date)`，`settle` 再清零，
  确保下一周期不重复计算已结息部分。

一句话：**先读取旧状态计算，再写入新状态**，这是“查询—记账”类逻辑的通用顺序。

**运行结果**（`src/01_savings_account`）：

```text
1	#21325302 账户已创建
#21325302	5	5000.00	5000.00
#21325302	25	-4000.00	1000.00
#21325302	90	6.78	1006.78
#21325302	余额: 1006.78
1	#58320212 账户已创建
#58320212	5	10000.00	10000.00
#58320212	25	-5000.00	5000.00
#58320212	90	21.58	5021.58
#58320212	余额: 5021.58
所有账户总金额 = 6028.36
sa0 余额 = 1006.78，年利率 = 1.50%
```

手工核对第一个账户：5000 元存 20 天（第 5 到 25 天）贡献 100000 元·日，
1000 元存 65 天（第 25 到 90 天）贡献 65000 元·日，合计 165000 元·日；
利息 = 165000 × 0.015 / 365 = 6.7808…，舍入到 6.78，余额 1006.78，与程序一致。
第二个账户同理得到 21.58。总金额 1006.78 + 5021.58 = 6028.36。

## 挑战题（拓展）

### 8. 改造：增加 `CreditAccount` 信用卡类，透支利率更高

**题目**：设计支持透支、且透支利率高于普通利率的信用卡账户。

**答案**：信用卡与储蓄账户的关键差异：

1. **余额可为负**：负余额表示欠款，取款上限是“当前余额 + 透支额度”；
2. **两种利率**：余额非负时按普通年利率 `rate`，余额为负时按更高的 `overdraftRate`；
3. **结息方向相反**：欠款时利息为负，记入账户后余额进一步减少（利滚利）；
4. **需要欠款查询**：`getDebt()` 返回 `max(0, -balance)`；
5. **总额仍为全类共享**：`static double total`，欠款账户对总额的贡献为负。

`credit_account.h` 的关键接口：

```cpp
class CreditAccount {
public:
    CreditAccount(int date, int id, double rate,
                  double creditLimit, double overdraftRate);
    void deposit(int date, double amount);
    void withdraw(int date, double amount);
    void settle(int date);
    void show() const;
    double getDebt() const;
    static double getTotal() { return total; }
private:
    void record(int date, double amount);
    double accumulate(int date) const;
    double applicableRate() const;
    // id, balance, rate, creditLimit, overdraftRate, lastDate, accumulation
    static double total;
};
```

关键实现：

```cpp
void CreditAccount::withdraw(int date, double amount) {
    if (amount > balance + creditLimit) {     // 可用额度 = 余额 + 透支额度
        std::cout << "超过可用额度，取款失败\n";
        return;
    }
    record(date, -amount);
}

void CreditAccount::settle(int date) {
    double interest = accumulate(date) * applicableRate() / 365.0;
    if (interest != 0.0) record(date, interest);   // 欠款时 interest<0，余额更负
    accumulation = 0.0;
}

double CreditAccount::applicableRate() const {
    return balance < 0.0 ? overdraftRate : rate;
}

double CreditAccount::getDebt() const {
    return balance < 0.0 ? -balance : 0.0;
}
```

设计取舍：

- **独立类**而不是直接继承 `SavingsAccount`：教材版 `balance/rate` 是 private，
  直接继承无法访问；要继承需把基类成员改为 protected 并把 `settle/withdraw` 设为 virtual，
  改动面大。信用卡的取款规则、计息规则都不同，独立实现更清晰；
- 若采用继承，建议 `class CreditAccount : public SavingsAccount`，基类提供 protected
  的 `balance/rate/lastDate/accumulation`，`withdraw` 与 `settle` 声明为 virtual 并 override；
- 本实现按“结息日余额符号”选择利率，是一种简化；真实银行会按每日余额分段计息，
  可在 `accumulate` 中按日拆分正负余额。

**运行结果**（`src/02_credit_account`）：

```text
1	信用卡 #9001 已开通，额度 5000.00
#9001	5	1000.00	1000.00
#9001	10	-3000.00	-2000.00
#9001	超过可用额度（余额 + 透支额度），取款失败
#9001	40	-27.12	-2027.12
#9001	余额: -2027.12	欠款: 2027.12	透支利率: 0.18
#9001	50	3000.00	972.88
#9001	余额: 972.88
信用卡总额 = 972.88
当前欠款 = 0.00
```

说明：第 10 天取 3000 后余额 -2000，未超 5000 额度；第 20 天再取 5000 需要
-2000 - 5000 = -7000，超过额度被拒；第 40 天结息，欠款 30 天按 18% 计息：
`(-2000×30 + 1000×5) × 0.18 / 365 ≈ -27.12`（含第 5 到 10 天的正余额累计），
余额变为 -2027.12；第 50 天还款 3000，余额 972.88，欠款清零。

### 9. 设计 `Date` 类，把“日期”抽象为类型

**题目**：增加 Date 类，替代原来的 `int date`。

**答案**：原来用 `int date` 表示“第几天”，可读性差且无法表达真实日期。
`Date` 类封装年/月/日，提供：

- 构造函数（默认 1970-01-01）；
- `isLeapYear()`、`daysInMonth()`：闰年与月份天数；
- `serial()`：距 1970-01-01 的天数，作为日期比较和求差的统一基准；
- `operator-`：两个日期相差的天数；
- `addDays(int)`：返回若干天后的日期，自动处理跨月、跨年、闰年；
- `operator<`、`operator==`：按时间先后比较；
- `toString()`：格式化为 `YYYY-MM-DD`。

```cpp
class Date {
public:
    Date(int year = 1970, int month = 1, int day = 1);
    int year() const; int month() const; int day() const;
    bool isLeapYear() const;
    int daysInMonth() const;
    long long serial() const;
    int operator-(const Date& other) const;
    Date addDays(int days) const;
    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;
    std::string toString() const;
private:
    static bool isLeap(int year);
    static int daysInMonth(int year, int month);
    int year_, month_, day_;
};
```

`serial()` 的实现按年、按月累加天数，再减 1（1970-01-01 为第 0 天）：

```cpp
long long Date::serial() const {
    long long total = 0;
    for (int y = 1970; y < year_; ++y)
        total += isLeap(y) ? 366 : 365;
    for (int m = 1; m < month_; ++m)
        total += daysInMonth(year_, m);
    return total + day_ - 1;
}

int Date::operator-(const Date& other) const {
    return static_cast<int>(serial() - other.serial());
}
```

账户随之改造：`SavingsAccount` 的所有 `int date` 参数改为 `const Date&`，
成员 `int lastDate` 改为 `Date lastDate`，`accumulate` 中 `date - lastDate` 直接得到天数：

```cpp
double SavingsAccount::accumulate(const Date& date) const {
    return accumulation + balance * (date - lastDate);
}
```

这样 `date - lastDate` 的语义从“两个整数相减”变成“两个日期相差多少天”，
类型系统能阻止把金额、账号误传给日期参数，`addDays` 也统一处理了闰年与月末。

**运行结果**（`src/03_date_class`）：

```text
开户日期: 2026-01-01
结息日期: 2026-03-31
相差天数 = 89
2026 是闰年? 否
2026-01 有 31 天
2026-01-01	#1001 账户已创建
#1001	2026-01-05	5000.00	5000.00
#1001	2026-01-25	-4000.00	1000.00
#1001	2026-03-31	6.78	1006.78
#1001	余额: 1006.78	最后交易日: 2026-03-31
总金额 = 1006.78
2024-02-28 加 1 天 = 2024-02-29
2024-03-01 减 1 天 = 2024-02-29
```

说明：2026-01-01 到 2026-03-31 共 89 天，与教材整数日期场景的 90 天口径相差 1 天
（教材把开户日算作第 1 天），利息仍按同一公式计算；2024 是闰年，2 月 28 日加一天
正确得到 2 月 29 日，3 月 1 日减一天也回到 2 月 29 日，验证了跨月/闰年逻辑。

### 10. 反思：本章 5 节知识在这个程序中分别在哪一行体现

**题目**：复盘本章五节知识在 `SavingsAccount` 程序中的落点。

**答案**：按“类与对象 → 构造/析构 → 静态成员 → 常成员 → 多文件组织”五节主线复盘：

| 节 | 知识点 | 在程序中的体现 |
| --- | --- | --- |
| 1. 类与对象、封装 | 用类把数据与操作封装，private 隐藏实现 | `account.h` 中 `class SavingsAccount` 的 `private:` 数据成员 `id/balance/rate/lastDate/accumulation`；外部只能通过 `deposit/withdraw/show` 访问 |
| 2. 构造函数与初始化 | 构造函数、初始化列表、对象生命周期 | `SavingsAccount::SavingsAccount(int date, int id, double rate) : id(id), balance(0.0), rate(rate), lastDate(date), accumulation(0.0)`；`main` 中 `SavingsAccount sa0(1, 21325302, 0.015);` 创建对象 |
| 3. 静态成员 | 静态数据成员、静态成员函数、类级共享 | `static double total;` 声明、`double SavingsAccount::total = 0.0;` 类外定义、`record` 中 `total += amount;`、`static double getTotal()` 与 `SavingsAccount::getTotal()` 调用 |
| 4. 常成员 | const 成员函数、const 对象/引用、只读接口 | `show() const`、`getBalance() const`、`getRate() const`、`accumulate(int) const`；`show()` 内只读成员；`getBalance()` 在 `withdraw` 中作为只读判断 |
| 5. 多文件组织与预处理 | 头文件/实现/主程序分离、头文件卫士、声明与定义 | `account.h` 的 `#ifndef __ACCOUNT_H__` 卫士与类声明；`account.cpp` 的成员函数定义和静态成员定义；`main.cpp` 只 `#include "account.h"` 并调用接口 |

进一步的对应关系：

- **private 辅助函数**：`record`、`accumulate` 不对用户开放，体现封装；
- **const 正确性**：`record` 内部调用 `accumulate`（const）合法，而 `settle` 因修改状态
  不能声明 const，正好演示“能加才加”；
- **静态成员与对象无关**：`total` 不随对象销毁而消失，`getTotal` 不需要对象；
- **构造初始化顺序**：初始化列表顺序应与成员声明顺序一致（`id, balance, rate, lastDate,
  accumulation`），否则可能触发 `-Wreorder` 警告；
- **多文件编译链接**：`main.cpp` 编译时只看到声明，链接阶段才把 `deposit` 等符号与
  `account.cpp` 的定义绑定，这正是三件套结构的意义。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/01_savings_account` | 基础 1–4、进阶 5–7、挑战 10 | 教材版 `SavingsAccount`，三文件结构、静态 total、结息与舍入 |
| `src/02_credit_account` | 挑战 8 | `CreditAccount` 信用卡：透支额度、双利率、欠款计息 |
| `src/03_date_class` | 挑战 9 | `Date` 类 + Date 版账户，日期差/加天数/闰年 |

编译与运行（每个目录，均为多文件一起编译）：

```bash
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

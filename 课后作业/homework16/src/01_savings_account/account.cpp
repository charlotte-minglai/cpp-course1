// SavingsAccount 的实现：静态成员定义、计息、记账、存取款。
#include "account.h"

#include <cmath>
#include <iostream>

// 静态数据成员必须在类外定义并初始化；类内只是声明。
// 这里必须写 SavingsAccount::total，不能只写 total。
double SavingsAccount::total = 0.0;

SavingsAccount::SavingsAccount(int date, int id, double rate)
    : id(id), balance(0.0), rate(rate), lastDate(date), accumulation(0.0) {
    std::cout << date << "\t#" << id << " 账户已创建\n";
}

// 记账：先结清截至 date 的累计余额，再更新余额与总额。
void SavingsAccount::record(int date, double amount) {
    accumulation = accumulate(date);          // 保存截至当日的元·日数
    lastDate = date;                          // 更新最后交易日期

    // 金额四舍五入到分：先放大 100 倍，加 0.5 后向下取整，再缩回 100 倍
    amount = std::floor(amount * 100.0 + 0.5) / 100.0;

    balance += amount;
    total += amount;
    std::cout << "#" << id << "\t" << date << "\t"
              << amount << "\t" << balance << '\n';
}

void SavingsAccount::deposit(int date, double amount) {
    record(date, amount);
}

void SavingsAccount::withdraw(int date, double amount) {
    if (amount > getBalance()) {
        std::cout << "#" << id << "\t余额不足，取款失败\n";
    } else {
        record(date, -amount);
    }
}

// 结息：用“元·日”累计数乘年利率除以 365，得到本期利息。
void SavingsAccount::settle(int date) {
    double interest = accumulate(date) * rate / 365.0;
    if (interest != 0.0) {
        record(date, interest);               // 把利息记入账户
    }
    accumulation = 0.0;                       // 新周期重新累计
}

void SavingsAccount::show() const {
    std::cout << "#" << id << "\t余额: " << balance;
}

// 只读计算：不修改对象，因此声明为 const。
double SavingsAccount::accumulate(int date) const {
    return accumulation + balance * (date - lastDate);
}

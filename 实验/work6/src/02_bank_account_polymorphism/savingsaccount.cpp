// 例8-8：储蓄账户类实现文件
#include "savingsaccount.h"

#include <string>

SavingsAccount::SavingsAccount(const Date &date, const std::string &id,
                               double rate)
    : Account(date, id), acc(date, 0), rate(rate)
{
}

void SavingsAccount::deposit(const Date &date, double amount,
                             const std::string &desc)
{
    record(date, amount, desc);
    acc.change(date, getBalance());
}

void SavingsAccount::withdraw(const Date &date, double amount,
                              const std::string &desc)
{
    if (amount > getBalance())
        error("not enough money");
    else
    {
        record(date, -amount, desc);
        acc.change(date, getBalance());
    }
}

void SavingsAccount::settle(const Date &date)
{
    if (date.getMonth() == 1)
    { // 每年的一月计算一次利息
        double interest = acc.getSum(date) * rate
                          / (date - Date(date.getYear() - 1, 1, 1));
        if (interest != 0)
            record(date, interest, "interest");
        acc.reset(date, getBalance());
    }
}

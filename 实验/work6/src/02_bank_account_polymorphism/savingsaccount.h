// 例8-8：储蓄账户类头文件
#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include <string>

#include "account.h"
#include "accumulator.h"
#include "date.h"

// 储蓄账户：按年利率计息，每年 1 月结算一次利息
class SavingsAccount : public Account
{
private:
    Accumulator acc; // 余额按日累加器
    double rate;     // 存款的年利率

public:
    SavingsAccount(const Date &date, const std::string &id, double rate);
    double getRate() const { return rate; }

    void deposit(const Date &date, double amount,
                 const std::string &desc) override;
    void withdraw(const Date &date, double amount,
                  const std::string &desc) override;
    void settle(const Date &date) override;
};

#endif // SAVINGSACCOUNT_H

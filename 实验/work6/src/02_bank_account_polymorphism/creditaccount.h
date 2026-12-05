// 例8-8：信用账户类头文件
#ifndef CREDITACCOUNT_H
#define CREDITACCOUNT_H

#include <string>

#include "account.h"
#include "accumulator.h"
#include "date.h"

// 信用账户：可以透支消费，按日计息，每年交一次年费
class CreditAccount : public Account
{
private:
    Accumulator acc; // 欠款按日累加器（欠款记为正值）
    double credit;   // 信用额度
    double rate;     // 日利率
    double fee;      // 年费

    double getDebt() const
    { // 当前欠款
        return getBalance() < 0 ? -getBalance() : 0;
    }

public:
    CreditAccount(const Date &date, const std::string &id, double credit,
                  double rate, double fee);
    double getCredit() const { return credit; }
    double getRate() const { return rate; }
    double getFee() const { return fee; }
    double getAvailableCredit() const { return credit - getDebt(); }

    void deposit(const Date &date, double amount,
                 const std::string &desc) override;
    void withdraw(const Date &date, double amount,
                  const std::string &desc) override;
    void settle(const Date &date) override;
    void show() const override;
};

#endif // CREDITACCOUNT_H

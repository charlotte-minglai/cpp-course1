// 例8-8：信用账户类实现文件
#include "creditaccount.h"

#include <iostream>
#include <string>
using namespace std;

CreditAccount::CreditAccount(const Date &date, const string &id,
                             double credit, double rate, double fee)
    : Account(date, id), acc(date, 0), credit(credit), rate(rate), fee(fee)
{
}

void CreditAccount::deposit(const Date &date, double amount,
                            const string &desc)
{
    record(date, amount, desc);
    acc.change(date, getDebt());
}

void CreditAccount::withdraw(const Date &date, double amount,
                             const string &desc)
{
    if (amount > getAvailableCredit())
        error("not enough credit");
    else
    {
        record(date, -amount, desc);
        acc.change(date, getDebt());
    }
}

void CreditAccount::settle(const Date &date)
{
    // 欠款按日累加，利息对账户来说是支出，记入负值
    double interest = acc.getSum(date) * rate;
    if (interest != 0)
        record(date, -interest, "interest");
    if (date.getMonth() == 1)
        record(date, -fee, "annual fee");
    acc.reset(date, getDebt());
}

void CreditAccount::show() const
{
    Account::show();
    cout << "\tAvailable credit:" << getAvailableCredit();
}

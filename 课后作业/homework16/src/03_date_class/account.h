// Date 重构版 SavingsAccount：所有日期参数由 int 改为 Date。
#ifndef ACCOUNT_DATE_H_
#define ACCOUNT_DATE_H_

#include "date.h"

class SavingsAccount {
public:
    SavingsAccount(const Date& date, int id, double rate);

    void deposit(const Date& date, double amount);
    void withdraw(const Date& date, double amount);
    void settle(const Date& date);
    void show() const;

    int getId() const { return id; }
    double getBalance() const { return balance; }
    double getRate() const { return rate; }
    static double getTotal() { return total; }

private:
    void record(const Date& date, double amount);
    double accumulate(const Date& date) const;

    int id;
    double balance;
    double rate;
    Date lastDate;             // 上次交易日期，现在是 Date 对象
    double accumulation;
    static double total;
};

#endif // ACCOUNT_DATE_H_

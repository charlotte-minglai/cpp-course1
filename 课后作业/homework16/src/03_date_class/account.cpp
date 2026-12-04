// Date 重构版 SavingsAccount 的实现。
#include "account.h"

#include <cmath>
#include <iostream>

double SavingsAccount::total = 0.0;

SavingsAccount::SavingsAccount(const Date& date, int id, double rate)
    : id(id), balance(0.0), rate(rate), lastDate(date), accumulation(0.0) {
    std::cout << date.toString() << "\t#" << id << " 账户已创建\n";
}

void SavingsAccount::record(const Date& date, double amount) {
    accumulation = accumulate(date);
    lastDate = date;
    amount = std::floor(amount * 100.0 + 0.5) / 100.0;
    balance += amount;
    total += amount;
    std::cout << "#" << id << "\t" << date.toString() << "\t"
              << amount << "\t" << balance << '\n';
}

void SavingsAccount::deposit(const Date& date, double amount) {
    record(date, amount);
}

void SavingsAccount::withdraw(const Date& date, double amount) {
    if (amount > getBalance()) {
        std::cout << "#" << id << "\t余额不足，取款失败\n";
    } else {
        record(date, -amount);
    }
}

void SavingsAccount::settle(const Date& date) {
    double interest = accumulate(date) * rate / 365.0;
    if (interest != 0.0) {
        record(date, interest);
    }
    accumulation = 0.0;
}

void SavingsAccount::show() const {
    std::cout << "#" << id << "\t余额: " << balance
              << "\t最后交易日: " << lastDate.toString();
}

double SavingsAccount::accumulate(const Date& date) const {
    return accumulation + balance * (date - lastDate);   // 日期相减得天数
}

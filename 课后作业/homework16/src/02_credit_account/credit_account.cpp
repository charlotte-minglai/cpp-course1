// CreditAccount 实现：允许在“余额 + 透支额度”范围内取款，欠款按透支利率计息。
#include "credit_account.h"

#include <cmath>
#include <iostream>

double CreditAccount::total = 0.0;

CreditAccount::CreditAccount(int date, int id, double rate,
                             double creditLimit, double overdraftRate)
    : id(id), balance(0.0), rate(rate), creditLimit(creditLimit),
      overdraftRate(overdraftRate), lastDate(date), accumulation(0.0) {
    std::cout << date << "\t信用卡 #" << id << " 已开通，额度 "
              << creditLimit << '\n';
}

void CreditAccount::record(int date, double amount) {
    accumulation = accumulate(date);
    lastDate = date;
    amount = std::floor(amount * 100.0 + 0.5) / 100.0;
    balance += amount;
    total += amount;
    std::cout << "#" << id << "\t" << date << "\t"
              << amount << "\t" << balance << '\n';
}

void CreditAccount::deposit(int date, double amount) {
    record(date, amount);
}

void CreditAccount::withdraw(int date, double amount) {
    // 可取款上限 = 当前余额 + 透支额度
    if (amount > balance + creditLimit) {
        std::cout << "#" << id << "\t超过可用额度（余额 + 透支额度），取款失败\n";
        return;
    }
    record(date, -amount);
}

void CreditAccount::settle(int date) {
    double interest = accumulate(date) * applicableRate() / 365.0;
    if (interest != 0.0) {
        record(date, interest);              // 欠款时 interest 为负，余额进一步减少
    }
    accumulation = 0.0;
}

void CreditAccount::show() const {
    std::cout << "#" << id << "\t余额: " << balance;
    if (balance < 0.0) {
        std::cout << "\t欠款: " << getDebt()
                  << "\t透支利率: " << overdraftRate;
    }
}

double CreditAccount::getDebt() const {
    return balance < 0.0 ? -balance : 0.0;
}

double CreditAccount::accumulate(int date) const {
    return accumulation + balance * (date - lastDate);
}

double CreditAccount::applicableRate() const {
    return balance < 0.0 ? overdraftRate : rate;
}

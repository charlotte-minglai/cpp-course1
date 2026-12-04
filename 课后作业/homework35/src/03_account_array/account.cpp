#include "account.h"

#include <iomanip>
#include <iostream>

int Account::liveCount_ = 0;

Account::Account(const std::string& id, const std::string& owner, double balance)
    : id_(id), owner_(owner), balance_(balance) {
    ++liveCount_;
}

Account::~Account() {
    --liveCount_;
}

bool Account::withdraw(double amount) {
    if (amount > balance_) {
        return false;
    }
    balance_ -= amount;
    return true;
}

void Account::display() const {
    std::cout << std::left << std::setw(8) << id_
              << std::setw(10) << owner_
              << std::right << std::setw(12) << std::fixed << std::setprecision(2)
              << balance_ << '\n';
}

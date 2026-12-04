#include "Card.h"

#include <iostream>

using namespace std;

Card::Card(const string &no, const string &owner, double balance)
    : cardNo(no), owner(owner), balance(balance) {}

void Card::show() const {
    cout << "[Card] no=" << cardNo << ", owner=" << owner
         << ", balance=" << balance << endl;
}

bool Card::consume(double amount) {
    if (amount <= 0 || amount > balance) {
        return false;
    }
    balance -= amount;
    return true;
}

void Card::recharge(double amount) {
    if (amount > 0) {
        balance += amount;
    }
}

#include "StudentCard.h"

#include <iostream>

using namespace std;

StudentCard::StudentCard(const string &no, const string &owner, double balance,
                         const string &school, double discount)
    : Card(no, owner, balance), school(school), discount(discount) {}

void StudentCard::show() const {
    cout << "[StudentCard] no=" << cardNo << ", owner=" << owner
         << ", balance=" << balance << ", school=" << school
         << ", discount=" << discount << endl;
}

bool StudentCard::pay(double amount) {
    if (amount <= 0) {
        return false;
    }
    // 复用基类的 consume，实际扣款为折后金额
    return consume(amount * discount);
}

void StudentCard::setDiscount(double d) {
    if (d > 0 && d <= 1) {
        discount = d;
    }
}

#include "StaffCard.h"

#include <iostream>

using namespace std;

StaffCard::StaffCard(const string &no, const string &owner, double balance,
                     const string &department, double subsidy)
    : Card(no, owner, balance), department(department), subsidy(subsidy) {}

void StaffCard::show() const {
    cout << "[StaffCard] no=" << cardNo << ", owner=" << owner
         << ", balance=" << balance << ", department=" << department
         << ", subsidy=" << subsidy << endl;
}

void StaffCard::grantSubsidy() {
    // balance 是基类 protected 成员，派生类可直接使用
    recharge(subsidy);
}

#include "account.h"

#include <iostream>
#include <memory>
#include <vector>

namespace {

void settleAll(std::vector<std::unique_ptr<Account>>& accounts) {
    for (auto& p : accounts) {
        p->settle();  // 动态绑定：按对象的动态类型调用对应的 settle
    }
}

void printAll(const std::vector<std::unique_ptr<Account>>& accounts) {
    for (const auto& p : accounts) {
        p->printStatus();
    }
}

}  // namespace

int main() {
    std::vector<std::unique_ptr<Account>> accounts;
    accounts.push_back(std::unique_ptr<Account>(new SavingsAccount("S1001", 1000.0)));
    accounts.push_back(std::unique_ptr<Account>(new CreditAccount("C2001", -500.0, 5000.0)));
    accounts.push_back(std::unique_ptr<Account>(new FundAccount("F3001", 10000.0, 1.0)));

    std::cout << "==== 结算前 ====\n";
    printAll(accounts);

    std::cout << "\n调用 settleAll：循环体内只有 p->settle() 一句，"
                 "三种账户各按自己的规则结算。\n\n";
    settleAll(accounts);

    std::cout << "==== 结算后 ====\n";
    printAll(accounts);
    std::cout << "\n说明：\n";
    std::cout << "  储蓄账户 1000.00 × 1.60% = 16.00，余额 1016.00\n";
    std::cout << "  信用账户 欠款 500.00 × 0.05% = 0.25，余额 -500.25\n";
    std::cout << "  基金账户 净值 1.00 → 1.02，份额 9850.00，市值 9850.00 → 10047.00\n\n";

    std::cout << "==== 流水 ====\n";
    for (const auto& p : accounts) {
        p->printRecord();
    }
    return 0;
}

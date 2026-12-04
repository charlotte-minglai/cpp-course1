#include "account.h"

#include <iomanip>
#include <iostream>

int main() {
    std::cout << "年利率 = " << std::fixed << std::setprecision(2)
              << Account::annualRate() * 100.0 << "%\n\n";

    std::cout << "==== 储蓄账户：结息 16 元的来历 ====\n";
    SavingsAccount savings("S1001", 1000.0, 100.0);
    std::cout << "结息前：\n";
    savings.printStatus();
    savings.settle();
    std::cout << "\n结息后：\n";
    savings.printStatus();
    std::cout << "验算：1000.00 × 1.6% = 16.00，余额 1000.00 + 16.00 = 1016.00\n\n";

    std::cout << "储蓄账户取款规则：最低留存 100.00\n";
    std::cout << "取款 950.00 " << (savings.withdraw(950.0) ? "成功" : "被拒绝") << '\n';
    std::cout << "取款 500.00 " << (savings.withdraw(500.0) ? "成功" : "被拒绝") << '\n';
    savings.printStatus();
    std::cout << '\n';
    savings.printRecord();

    std::cout << "\n==== 信用账户：欠款与透支利息 ====\n";
    CreditAccount credit("C2001", -500.0, 5000.0);
    credit.printStatus();
    credit.settle();
    std::cout << "透支 500.00 × 0.05% = 0.25，余额变为 -500.25\n";
    credit.printStatus();
    std::cout << "信用额度 = " << std::fixed << std::setprecision(2) << credit.creditLimit() << '\n';
    std::cout << "取款 4800.00 " << (credit.withdraw(4800.0) ? "成功" : "被拒绝") << '\n';
    credit.printStatus();
    std::cout << '\n';
    credit.printRecord();
    return 0;
}

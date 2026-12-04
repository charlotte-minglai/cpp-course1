// 教材示例场景：两个储蓄账户的存取款、结息与总额统计。
#include "account.h"

#include <iomanip>
#include <iostream>

int main() {
    std::cout << std::fixed << std::setprecision(2);

    SavingsAccount sa0(1, 21325302, 0.015);   // 1 月 1 日开户，年利率 1.5%
    sa0.deposit(5, 5000);
    sa0.withdraw(25, 4000);
    sa0.settle(90);
    sa0.show();
    std::cout << '\n';

    SavingsAccount sa1(1, 58320212, 0.015);
    sa1.deposit(5, 10000);
    sa1.withdraw(25, 5000);
    sa1.settle(90);
    sa1.show();
    std::cout << '\n';

    std::cout << "所有账户总金额 = " << SavingsAccount::getTotal() << '\n';
    std::cout << "sa0 余额 = " << sa0.getBalance()
              << "，年利率 = " << sa0.getRate() * 100.0 << "%\n";
    return 0;
}

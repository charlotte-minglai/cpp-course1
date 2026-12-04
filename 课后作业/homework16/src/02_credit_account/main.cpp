// 信用卡场景：正常消费、透支、超额取款被拒、按高利率结息。
#include "credit_account.h"

#include <iomanip>
#include <iostream>

int main() {
    std::cout << std::fixed << std::setprecision(2);

    CreditAccount ca(1, 9001, 0.015, 5000.0, 0.18);  // 正常 1.5%，透支 18%
    ca.deposit(5, 1000);
    ca.withdraw(10, 3000);        // 余额 1000，可透支 5000，成功，余额 -2000
    ca.withdraw(20, 5000);        // 需要 7000 额度，超过 5000 + (-2000)，失败

    ca.settle(40);                // 欠款 30 天，按 18% 计息
    ca.show();
    std::cout << '\n';

    ca.deposit(50, 3000);         // 还款，余额 972.88 左右
    ca.show();
    std::cout << '\n';

    std::cout << "信用卡总额 = " << CreditAccount::getTotal() << '\n';
    std::cout << "当前欠款 = " << ca.getDebt() << '\n';
    return 0;
}

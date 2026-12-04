// 演示 Date 类型：构造、格式化、日期差、加天数，以及 Date 版账户的计息。
#include "account.h"

#include <iomanip>
#include <iostream>

int main() {
    std::cout << std::fixed << std::setprecision(2);

    Date openDate(2026, 1, 1);
    Date settleDate = openDate.addDays(89);       // 2026-03-31

    std::cout << "开户日期: " << openDate.toString() << '\n';
    std::cout << "结息日期: " << settleDate.toString() << '\n';
    std::cout << "相差天数 = " << (settleDate - openDate) << '\n';
    std::cout << "2026 是闰年? " << (openDate.isLeapYear() ? "是" : "否") << '\n';
    std::cout << "2026-01 有 " << openDate.daysInMonth() << " 天\n";

    SavingsAccount sa(openDate, 1001, 0.015);
    sa.deposit(openDate.addDays(4), 5000);
    sa.withdraw(openDate.addDays(24), 4000);
    sa.settle(settleDate);
    sa.show();
    std::cout << '\n';
    std::cout << "总金额 = " << SavingsAccount::getTotal() << '\n';

    Date leapDay(2024, 2, 28);
    std::cout << "2024-02-28 加 1 天 = "
              << leapDay.addDays(1).toString() << '\n';
    std::cout << "2024-03-01 减 1 天 = "
              << Date(2024, 3, 1).addDays(-1).toString() << '\n';
    return 0;
}

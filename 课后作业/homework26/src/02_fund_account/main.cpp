#include "account.h"

#include <iomanip>
#include <iostream>

int main() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "==== 基金账户规则 ====\n";
    std::cout << "申购费 1.50%，赎回费 0.50%，每日净值增长 2.00%\n\n";

    FundAccount fund("F3001", 10000.0, 1.0);
    std::cout << "申购后：\n";
    fund.printStatus();
    std::cout << "份额 = " << fund.units() << "，净值 = " << fund.nav()
              << "，市值 = " << fund.marketValue() << '\n';
    std::cout << "计算：10000.00 × (1 - 1.5%) = 9850.00，按净值 1.0000 确认 9850.00 份\n\n";

    fund.settle();
    std::cout << "净值上涨 2% 后：\n";
    fund.printStatus();
    std::cout << "净值 = " << fund.nav() << "，市值 = " << fund.marketValue() << '\n';
    std::cout << "计算：9850.00 × 1.0200 = 10047.00\n\n";

    std::cout << "赎回 1000.00 " << (fund.withdraw(1000.0) ? "成功" : "失败") << '\n';
    std::cout << "赎回费 = 1000.00 × 0.5% = 5.00，实得 995.00\n";
    std::cout << "剩余市值 = 10047.00 - 1000.00 = 9047.00\n";
    fund.printStatus();
    std::cout << "份额 = " << fund.units() << "，净值 = " << fund.nav()
              << "，市值 = " << fund.marketValue() << "\n\n";

    std::cout << "==== 非虚函数的问题：通过基类指针调用 settle ====\n";
    Account* p = &fund;
    std::cout << "调用前：基类 getBalance = " << fund.getBalance()
              << "，基金市值 = " << fund.marketValue() << '\n';
    p->settle();  // 静态类型是 Account*，非虚函数绑定到 Account::settle
    std::cout << "调用后：基类 getBalance = " << fund.getBalance()
              << "，基金市值 = " << fund.marketValue() << '\n';
    std::cout << "说明：p->settle() 执行的是 Account::settle（按 1.6% 计息），"
                 "而不是 FundAccount::settle（按净值增长）。\n";
    std::cout << "基类余额被加了利息，但份额和净值没有变化，账面价值与市值不一致。\n\n";

    fund.printRecord();
    return 0;
}

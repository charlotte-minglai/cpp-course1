// 进阶题 ④：Card 基类 + StudentCard / StaffCard 派生类的代码框架
#include <iostream>

#include "Card.h"
#include "StaffCard.h"
#include "StudentCard.h"

using namespace std;

int main() {
    StudentCard sc("S2025001", "Li Ming", 100.0, "Wuhan University", 0.8);
    sc.show();
    cout << "pay 30.00 (20% off) -> " << (sc.pay(30.0) ? "ok" : "failed") << endl;
    sc.show();

    StaffCard st("T1001", "Wang Fang", 200.0, "Computer Science", 1500.0);
    st.show();
    st.grantSubsidy();                 // 发放补贴，复用基类 recharge
    cout << "consume 800.00 -> " << (st.consume(800.0) ? "ok" : "failed") << endl;
    st.show();

    // 公有继承的类型兼容：派生类对象可以绑定到基类引用
    Card &ref = sc;                    // 本章 show 不是虚函数，静态绑定到 Card::show
    cout << "\nthrough Card& : ";
    ref.show();

    return 0;
}

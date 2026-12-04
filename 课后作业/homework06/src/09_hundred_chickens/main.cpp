// 挑战题 1：百钱买百鸡（枚举法）
// 公鸡 5 文一只，母鸡 3 文一只，小鸡 1 文三只；
// 100 文买 100 只鸡，问公鸡、母鸡、小鸡各多少只。
#include <iostream>

int main() {
    int solutions = 0;
    std::cout << "百钱买百鸡的全部解：\n";
    std::cout << "公鸡  母鸡  小鸡\n";
    for (int rooster = 0; rooster <= 20; ++rooster) {          // 5*20=100，最多 20 只
        for (int hen = 0; hen <= 33; ++hen) {                  // 3*33=99，最多 33 只
            int chick = 100 - rooster - hen;
            if (chick < 0 || chick % 3 != 0) {
                continue;                                      // 小鸡必须 3 的倍数
            }
            int cost = rooster * 5 + hen * 3 + chick / 3;
            if (cost == 100) {
                ++solutions;
                std::cout << rooster << "    " << hen << "    " << chick << '\n';
            }
        }
    }
    std::cout << "共 " << solutions << " 组解。\n";
    return 0;
}

// 洛谷 P1421 小玉买文具
// 题目：班主任给小玉 a 元 b 角，一支签字笔 1 元 9 角（19 角），
//       求最多能买多少支。
// 输入样例：10 3        输出样例：5
#include <iostream>

int main() {
    int a = 0, b = 0;
    if (!(std::cin >> a >> b)) {
        std::cerr << "input error\n";
        return 1;
    }
    const int total_jiao = a * 10 + b;
    const int price_jiao = 19;
    std::cout << total_jiao / price_jiao << '\n';
    return 0;
}

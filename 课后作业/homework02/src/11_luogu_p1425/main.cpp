// 洛谷 P1425 小鱼的游泳时间
// 题目：从 a 时 b 分游到当天的 c 时 d 分，输出一共游了多少小时多少分钟。
// 输入样例：12 50 19 10        输出样例：6 20
#include <iostream>

int main() {
    int a = 0, b = 0, c = 0, d = 0;
    if (!(std::cin >> a >> b >> c >> d)) {
        std::cerr << "input error\n";
        return 1;
    }
    const int start = a * 60 + b;
    const int finish = c * 60 + d;
    const int total = finish - start;
    std::cout << total / 60 << ' ' << total % 60 << '\n';
    return 0;
}

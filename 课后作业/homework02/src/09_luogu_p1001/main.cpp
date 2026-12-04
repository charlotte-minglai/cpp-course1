// 洛谷 P1001 A+B Problem
// 题目：输入两个整数 a、b，输出它们的和。
// 输入样例：1 2        输出样例：3
#include <iostream>

int main() {
    long long a = 0, b = 0;
    if (!(std::cin >> a >> b)) {
        std::cerr << "input error\n";
        return 1;
    }
    std::cout << a + b << '\n';
    return 0;
}

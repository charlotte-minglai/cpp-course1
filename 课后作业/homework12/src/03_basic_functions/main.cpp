// 实现 max、min、swap、factorial 四个基础函数
#include <iostream>

int maxOf(int a, int b) {
    return a > b ? a : b;
}

double maxOf(double a, double b) {
    return a > b ? a : b;
}

int minOf(int a, int b) {
    return a < b ? a : b;
}

void swapValues(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

unsigned long long factorial(int n) {
    if (n < 0) return 0;                       // 负数没有阶乘，返回 0 表示错误
    unsigned long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= static_cast<unsigned long long>(i);
    }
    return result;
}

int main() {
    std::cout << "maxOf(3, 7) = " << maxOf(3, 7)
              << "，maxOf(2.5, 1.5) = " << maxOf(2.5, 1.5) << "\n";
    std::cout << "minOf(3, 7) = " << minOf(3, 7) << "\n";

    int a = 3, b = 8;
    std::cout << "交换前：a = " << a << "，b = " << b << "\n";
    swapValues(a, b);
    std::cout << "交换后：a = " << a << "，b = " << b << "\n";

    std::cout << "0! = " << factorial(0) << "\n";
    std::cout << "5! = " << factorial(5) << "\n";
    std::cout << "10! = " << factorial(10) << "\n";
    std::cout << "20! = " << factorial(20) << "\n";
    std::cout << "注意：21! 已超出 unsigned long long 的范围。\n";
    return 0;
}

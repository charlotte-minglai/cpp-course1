// 进阶题 4：Fibonacci 数列前 30 项
#include <iomanip>
#include <iostream>

int main() {
    // F(1)=1, F(2)=1，用滚动变量迭代，避免递归重复计算
    unsigned long long a = 1;
    unsigned long long b = 1;
    std::cout << "Fibonacci 前 30 项（F(1)=1，F(2)=1）：\n";
    for (int i = 1; i <= 30; ++i) {
        std::cout << "F(" << std::setw(2) << i << ") = " << std::setw(7) << a;
        if (i % 5 == 0) {
            std::cout << '\n';
        } else {
            std::cout << "    ";
        }
        unsigned long long next = a + b;
        a = b;
        b = next;
    }

    // 顺便看相邻两项之比趋近黄金分割
    a = 1;
    b = 1;
    for (int i = 2; i <= 30; ++i) {
        unsigned long long next = a + b;
        a = b;
        b = next;
    }
    std::cout << "\nF(30)/F(29) = " << std::fixed << std::setprecision(6)
              << static_cast<double>(a) / (b - a) << "（黄金分割 1.618034）\n";
    return 0;
}

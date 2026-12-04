// OJ 三道递归题：Fibonacci、汉诺塔、N 的阶乘
#include <iostream>
#include <string>

unsigned long long fibonacci(int n) {
    if (n < 2) return static_cast<unsigned long long>(n);
    unsigned long long a = 0, b = 1;
    for (int i = 2; i <= n; ++i) {
        unsigned long long next = a + b;
        a = b;
        b = next;
    }
    return b;
}

void hanoi(int n, char from, char to, char aux, int& moves) {
    if (n == 0) return;
    hanoi(n - 1, from, aux, to, moves);
    ++moves;
    std::cout << "  第 " << moves << " 步：" << from << " -> " << to << "\n";
    hanoi(n - 1, aux, to, from, moves);
}

unsigned long long hanoiMoves(int n) {
    return (1ULL << n) - 1;   // 2^n - 1
}

unsigned long long factorial(int n) {
    if (n < 0) return 0;
    if (n <= 1) return 1;
    return static_cast<unsigned long long>(n) * factorial(n - 1);
}

int main() {
    std::cout << "1) Fibonacci：fib(10) = " << fibonacci(10)
              << "，fib(50) = " << fibonacci(50) << "\n";

    std::cout << "2) 汉诺塔 n = 3：\n";
    int moves = 0;
    hanoi(3, 'A', 'C', 'B', moves);
    std::cout << "   共 " << moves << " 步，公式 2^3 - 1 = " << hanoiMoves(3) << "\n";

    std::cout << "3) n = 20 的汉诺塔步数 = " << hanoiMoves(20) << "（不再打印每一步）\n";

    std::cout << "4) 阶乘：0! = " << factorial(0)
              << "，5! = " << factorial(5)
              << "，20! = " << factorial(20) << "\n";
    std::cout << "   21! 已超过 unsigned long long 最大值 18446744073709551615，"
                 "需要大整数库。\n";
    return 0;
}

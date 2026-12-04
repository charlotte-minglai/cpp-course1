// 基础题 2：constexpr 阶乘与斐波那契
// C++14 起 constexpr 函数体内允许局部变量和循环；C++11 只能写 return 单表达式。
#include <iostream>

constexpr unsigned long long factorial(int n) {
    unsigned long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= static_cast<unsigned long long>(i);
    }
    return result;
}

constexpr unsigned long long fib(int n) {
    if (n < 2) {
        return static_cast<unsigned long long>(n);
    }
    unsigned long long a = 0, b = 1;
    for (int i = 2; i <= n; ++i) {
        unsigned long long next = a + b;
        a = b;
        b = next;
    }
    return b;
}

// 编译期断言：若结果不对，程序根本编译不过，这就是“编译期计算”的直接证据
static_assert(factorial(0) == 1ULL, "0! 应为 1");
static_assert(factorial(5) == 120ULL, "5! 应为 120");
static_assert(factorial(10) == 3628800ULL, "10! 应为 3628800");
static_assert(factorial(20) == 2432902008176640000ULL, "20! 仍在 64 位无符号范围内");
static_assert(fib(0) == 0ULL && fib(1) == 1ULL, "斐波那契初值");
static_assert(fib(10) == 55ULL, "fib(10) 应为 55");
static_assert(fib(30) == 832040ULL, "fib(30) 应为 832040");

int main() {
    std::cout << "=== constexpr 阶乘 ===\n";
    for (int i = 0; i <= 12; ++i) {
        std::cout << i << "! = " << factorial(i) << '\n';
    }
    std::cout << "20! = " << factorial(20)
              << "（unsigned long long 上限 18446744073709551615）\n";

    std::cout << "\n=== constexpr 斐波那契 ===\n";
    for (int i = 0; i <= 20; ++i) {
        std::cout << "fib(" << i << ") = " << fib(i) << '\n';
    }

    // 编译期结果还能直接当数组长度，进一步说明它是常量表达式
    constexpr auto v = factorial(6);
    int arr[v] = {};
    std::cout << "\nfactorial(6) = " << v
              << "，用作数组长度后元素个数 = " << sizeof(arr) / sizeof(arr[0]) << '\n';
    std::cout << "fib(20) = " << fib(20) << '\n';
    return 0;
}

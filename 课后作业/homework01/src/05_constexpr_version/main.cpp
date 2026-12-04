// 用 constexpr 改写 max / min / gcd：
// 参数为常量表达式时在编译期完成计算，否则退化为普通函数调用。
#include <iostream>

constexpr int cmax(int a, int b) {
    return a > b ? a : b;
}

constexpr int cmin(int a, int b) {
    return a < b ? a : b;
}

constexpr int cgcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

// 编译期断言：若 constexpr 没有在编译期求值，这里会直接编译失败
static_assert(cmax(3, 5) == 5, "cmax should be evaluated at compile time");
static_assert(cmin(3, 5) == 3, "cmin should be evaluated at compile time");
static_assert(cgcd(1071, 462) == 21, "cgcd should be evaluated at compile time");

int main() {
    constexpr int compile_time_max = cmax(3, 5);
    constexpr int compile_time_gcd = cgcd(1071, 462);

    std::cout << "compile-time cmax(3, 5)      = " << compile_time_max << '\n';
    std::cout << "compile-time cgcd(1071, 462) = " << compile_time_gcd << '\n';

    int a = 48;
    int b = 18;
    std::cout << "run-time cmin(a, b)          = " << cmin(a, b) << '\n';
    std::cout << "run-time cgcd(a, b)          = " << cgcd(a, b) << '\n';
    std::cout << "sizeof(compile_time_max)     = " << sizeof(compile_time_max)
              << " byte(s)\n";
    return 0;
}

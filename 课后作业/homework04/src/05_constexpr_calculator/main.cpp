// L3 constexpr 计算器：阶乘、整数幂、浮点幂，并验证能被模板元编程调用。
#include <array>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <type_traits>

constexpr long long factorial(int n) {
    if (n < 0) return 0;
    long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

constexpr long long ipow(int base, int exp) {
    if (exp < 0) return 0;
    long long result = 1;
    for (int i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;
}

constexpr double dpow(double base, int exp) {
    if (exp < 0) {
        return 1.0 / dpow(base, -exp);
    }
    double result = 1.0;
    for (int i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;
}

// 模板元编程：非类型模板参数 N 直接调用 constexpr 函数
template <int N>
struct Factorial {
    static constexpr long long value = factorial(N);
};

template <int N>
struct PowerOfTwo {
    static constexpr long long value = ipow(2, N);
};

// 编译期断言：如果 constexpr 不能在编译期求值，这些行会直接编译失败
static_assert(factorial(0) == 1, "0! = 1");
static_assert(factorial(5) == 120, "5! = 120");
static_assert(factorial(10) == 3628800, "10! = 3628800");
static_assert(ipow(2, 10) == 1024, "2^10 = 1024");
static_assert(dpow(2.0, 10) == 1024.0, "2.0^10 = 1024.0");
static_assert(Factorial<4>::value == 24, "Factorial<4> = 24");
static_assert(PowerOfTwo<10>::value == 1024, "PowerOfTwo<10> = 1024");
static_assert(std::integral_constant<long long, factorial(5)>::value == 120,
              "integral_constant can use factorial(5)");

int main() {
    std::cout << "factorial(0..10):";
    for (int i = 0; i <= 10; ++i) {
        std::cout << ' ' << factorial(i);
    }
    std::cout << '\n';

    std::cout << "ipow(2, 10)   = " << ipow(2, 10) << '\n';
    std::cout << "ipow(3, 4)    = " << ipow(3, 4) << '\n';
    std::cout << "dpow(1.5, 3)  = " << std::fixed << std::setprecision(3)
              << dpow(1.5, 3) << '\n';
    std::cout << "dpow(2.0, 10) = " << std::fixed << std::setprecision(1)
              << dpow(2.0, 10) << '\n';

    std::cout << "Factorial<6>::value   = " << Factorial<6>::value << '\n';
    std::cout << "PowerOfTwo<10>::value = " << PowerOfTwo<10>::value << '\n';

    // 用编译期阶乘作为数组长度，验证 constexpr 结果能进入类型系统
    std::array<int, static_cast<std::size_t>(Factorial<4>::value)> buffer{};
    std::cout << "std::array size (4!)  = " << buffer.size() << '\n';
    return 0;
}

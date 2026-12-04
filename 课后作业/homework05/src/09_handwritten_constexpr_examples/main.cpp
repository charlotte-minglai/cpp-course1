// 挑战题 4（手写版）：与 AI 版做同样四件事，但不使用模板，代码直白。
// 风格特征：函数各司其职、名字短、循环显式，注释只解释关键点。
#include <iostream>

// 阶乘：循环写法，返回 unsigned long long
constexpr unsigned long long fact(int n) {
    unsigned long long r = 1;
    for (int i = 2; i <= n; ++i) {
        r *= static_cast<unsigned long long>(i);
    }
    return r;
}

// 斐波那契第 n 项：滚动变量，避免递归的指数开销
constexpr unsigned long long fib(int n) {
    unsigned long long a = 0;
    unsigned long long b = 1;
    for (int i = 0; i < n; ++i) {
        unsigned long long t = a + b;
        a = b;
        b = t;
    }
    return a;
}

// 素数判定：试除到 d*d > n
constexpr bool prime(int n) {
    if (n < 2) {
        return false;
    }
    for (int d = 2; d * d <= n; ++d) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

// 统计 [lo, hi] 的素数个数
constexpr int count_prime(int lo, int hi) {
    int c = 0;
    for (int i = lo; i <= hi; ++i) {
        if (prime(i)) {
            ++c;
        }
    }
    return c;
}

// 平方和 1^2+...+n^2，直接用公式 n(n+1)(2n+1)/6
constexpr int square_sum(int n) {
    return n * (n + 1) * (2 * n + 1) / 6;
}

static_assert(fact(10) == 3628800ULL, "10! 校验");
static_assert(fib(20) == 6765ULL, "fib(20) 校验");
static_assert(prime(97) && !prime(100), "素数判定校验");
static_assert(count_prime(2, 100) == 25, "100 以内素数个数校验");
static_assert(square_sum(8) == 204, "平方和公式校验");

int main() {
    std::cout << "[手写版] 10! = " << fact(10) << '\n';
    std::cout << "[手写版] fib(20) = " << fib(20) << '\n';
    std::cout << "[手写版] 100 以内素数个数 = " << count_prime(2, 100) << '\n';
    std::cout << "[手写版] 1^2+...+8^2 = " << square_sum(8) << '\n';
    std::cout << "[手写版] 1..8 的平方：";
    for (int i = 1; i <= 8; ++i) {
        std::cout << i * i << ' ';
    }
    std::cout << '\n';
    return 0;
}

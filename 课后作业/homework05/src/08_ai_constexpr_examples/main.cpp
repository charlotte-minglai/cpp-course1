// 挑战题 4（AI 版）：让 AI 生成的一组 constexpr 例题
// 风格特征：模板化、泛型、统一用 std::array，注释按“契约”写，
// 并集中用 static_assert 做编译期自测。
#include <array>
#include <cstddef>
#include <iostream>

// 编译期阶乘：对任意算术类型都成立
template <typename T>
constexpr T factorial(T n) {
    T result = T{1};
    for (T i = T{2}; i <= n; ++i) {
        result *= i;
    }
    return result;
}

// 编译期斐波那契：返回第 n 项
template <typename T>
constexpr T fibonacci(T n) {
    T a = T{0};
    T b = T{1};
    for (T i = T{0}; i < n; ++i) {
        T next = a + b;
        a = b;
        b = next;
    }
    return a;
}

// 编译期素数判定：试除法到 sqrt(n)
template <typename T>
constexpr bool is_prime(T n) {
    if (n < T{2}) {
        return false;
    }
    for (T d = T{2}; d * d <= n; ++d) {
        if (n % d == T{0}) {
            return false;
        }
    }
    return true;
}

// 编译期生成 [1..N] 的平方表
template <std::size_t N>
constexpr std::array<int, N> squares() {
    std::array<int, N> table{};
    for (std::size_t i = 0; i < N; ++i) {
        table[i] = static_cast<int>((i + 1) * (i + 1));
    }
    return table;
}

// 编译期统计 [lo, hi] 中的素数个数
template <typename T>
constexpr int prime_count(T lo, T hi) {
    int count = 0;
    for (T n = lo; n <= hi; ++n) {
        if (is_prime(n)) {
            ++count;
        }
    }
    return count;
}

// 集中自测：任何一条不满足都会导致编译失败
namespace compile_time_tests {
static_assert(factorial(10) == 3628800, "10! 应为 3628800");
static_assert(fibonacci(20) == 6765, "fib(20) 应为 6765");
static_assert(is_prime(97), "97 是素数");
static_assert(!is_prime(100), "100 不是素数");
static_assert(prime_count(2, 100) == 25, "100 以内有 25 个素数");
constexpr auto SQ = squares<8>();
static_assert(SQ[0] == 1 && SQ[7] == 64, "平方表边界正确");
// 注意：std::accumulate 在 C++20 才 constexpr，这里自己写编译期求和
constexpr int sum_of(const std::array<int, 8>& a) {
    int s = 0;
    for (int v : a) {
        s += v;
    }
    return s;
}
static_assert(sum_of(SQ) == 204, "平方和 1^2+...+8^2 = 204");
}  // namespace compile_time_tests

int main() {
    std::cout << "[AI 版] 10! = " << factorial(10) << '\n';
    std::cout << "[AI 版] fib(20) = " << fibonacci(20) << '\n';
    std::cout << "[AI 版] 100 以内素数个数 = " << prime_count(2, 100) << '\n';
    std::cout << "[AI 版] 前 8 个平方数：";
    for (int v : squares<8>()) {
        std::cout << v << ' ';
    }
    std::cout << '\n';
    return 0;
}

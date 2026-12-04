// 挑战题 2：constexpr 埃拉托色尼筛法，编译期算出 1000 以内的素数
#include <array>
#include <iostream>

constexpr int LIMIT = 1000;

struct Sieve {
    std::array<bool, LIMIT> marked{};

    constexpr Sieve() {
        for (int i = 2; i < LIMIT; ++i) {
            marked[i] = true;
        }
        for (int i = 2; i * i < LIMIT; ++i) {
            if (marked[i]) {
                for (int j = i * i; j < LIMIT; j += i) {
                    marked[j] = false;
                }
            }
        }
    }

    constexpr bool is_prime(int n) const {
        return n >= 2 && n < LIMIT && marked[n];
    }

    constexpr int count() const {
        int c = 0;
        for (int i = 2; i < LIMIT; ++i) {
            if (marked[i]) {
                ++c;
            }
        }
        return c;
    }
};

constexpr Sieve SIEVE{};

// 经典结论：1000 以内有 168 个素数，100 以内有 25 个
static_assert(SIEVE.count() == 168, "1000 以内的素数个数应为 168");
static_assert(SIEVE.is_prime(2), "2 是素数");
static_assert(SIEVE.is_prime(997), "997 是素数");
static_assert(!SIEVE.is_prime(1), "1 不是素数");
static_assert(!SIEVE.is_prime(999), "999 = 3*333 不是素数");
static_assert(!SIEVE.is_prime(1000), "1000 超出范围，按非素数处理");

int main() {
    std::cout << "100 以内的素数：\n";
    int per_line = 0;
    for (int i = 2; i < 100; ++i) {
        if (SIEVE.is_prime(i)) {
            std::cout << i << ' ';
            if (++per_line % 10 == 0) {
                std::cout << '\n';
            }
        }
    }
    std::cout << "\n\n1000 以内的素数总数：" << SIEVE.count() << '\n';
    std::cout << "最大的三个：991 " << (SIEVE.is_prime(991) ? "是素数" : "不是")
              << "，997 " << (SIEVE.is_prime(997) ? "是素数" : "不是")
              << "，999 " << (SIEVE.is_prime(999) ? "是素数" : "不是") << '\n';
    return 0;
}

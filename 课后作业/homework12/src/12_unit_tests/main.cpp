// 自动生成风格的单元测试：覆盖 L1/L2 的函数与 Money 基本运算
#include <iostream>
#include <string>

int passed = 0;
int failed = 0;

#define CHECK_EQ(actual, expected)                                              \
    do {                                                                        \
        auto actualValue = (actual);                                            \
        auto expectedValue = (expected);                                        \
        if (actualValue == expectedValue) {                                     \
            ++passed;                                                           \
            std::cout << "[PASS] " << #actual << " == " << #expected << "\n";   \
        } else {                                                                \
            ++failed;                                                           \
            std::cout << "[FAIL] " << #actual << " = " << actualValue           \
                      << "，期望 " << expectedValue << "（第 " << __LINE__      \
                      << " 行）\n";                                             \
        }                                                                       \
    } while (0)

template <typename T>
T maxOf(T a, T b) { return a > b ? a : b; }

template <typename T>
T minOf(T a, T b) { return a < b ? a : b; }

template <typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

unsigned long long factorial(int n) {
    if (n <= 1) return 1;
    return static_cast<unsigned long long>(n) * factorial(n - 1);
}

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

unsigned long long hanoiMoves(int n) { return (1ULL << n) - 1; }

struct Money {
    long long cents;
};

Money addMoney(Money a, Money b) { return Money{a.cents + b.cents}; }
Money multiplyMoney(Money a, int factor) { return Money{a.cents * factor}; }

int main() {
    std::cout << "===== L1 函数测试 =====\n";
    CHECK_EQ(maxOf(3, 7), 7);
    CHECK_EQ(maxOf(-2, -5), -2);
    CHECK_EQ(maxOf(2.5, 1.5), 2.5);
    CHECK_EQ(maxOf(std::string("apple"), std::string("banana")), std::string("banana"));

    CHECK_EQ(minOf(3, 7), 3);
    CHECK_EQ(minOf(-2, -5), -5);

    int x = 1, y = 2;
    swapValues(x, y);
    CHECK_EQ(x, 2);
    CHECK_EQ(y, 1);

    std::string s1 = "left", s2 = "right";
    swapValues(s1, s2);
    CHECK_EQ(s1, std::string("right"));
    CHECK_EQ(s2, std::string("left"));

    CHECK_EQ(factorial(0), 1ULL);
    CHECK_EQ(factorial(5), 120ULL);
    CHECK_EQ(factorial(10), 3628800ULL);
    CHECK_EQ(factorial(20), 2432902008176640000ULL);

    std::cout << "===== L2 递归测试 =====\n";
    CHECK_EQ(fibonacci(0), 0ULL);
    CHECK_EQ(fibonacci(10), 55ULL);
    CHECK_EQ(fibonacci(20), 6765ULL);
    CHECK_EQ(hanoiMoves(3), 7ULL);
    CHECK_EQ(hanoiMoves(10), 1023ULL);

    std::cout << "===== Money 运算测试 =====\n";
    Money a{1250};   // 12.50 元
    Money b{375};    // 3.75 元
    CHECK_EQ(addMoney(a, b).cents, 1625LL);
    CHECK_EQ(multiplyMoney(a, 3).cents, 3750LL);

    std::cout << "===== 汇总 =====\n";
    std::cout << "通过 " << passed << " 项，失败 " << failed << " 项\n";
    if (failed == 0) {
        std::cout << "全部测试通过。\n";
    }
    return failed == 0 ? 0 : 1;
}

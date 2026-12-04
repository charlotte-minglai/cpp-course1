// 演示 constexpr（C++11）：编译期常量与编译期函数，替代宏常量。
#include <array>
#include <iostream>

constexpr int square(int x) { return x * x; }
constexpr long long factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1);
}

constexpr int MAX = 100;
constexpr double PI = 3.14159265358979323846;

static_assert(square(5) == 25, "square(5) 应在编译期等于 25");
static_assert(factorial(5) == 120, "5! 应在编译期等于 120");

int main() {
    int table[square(3)] = {0};          // 数组长度是编译期常量
    std::array<int, square(4)> fixed{};  // 模板实参也要求编译期常量

    std::cout << "constexpr MAX = " << MAX << '\n';
    std::cout << "constexpr PI = " << PI << '\n';
    std::cout << "square(3) = " << square(3)
              << "，table 元素个数 = " << sizeof(table) / sizeof(table[0]) << '\n';
    std::cout << "square(4) = " << square(4)
              << "，std::array 大小 = " << fixed.size() << '\n';
    std::cout << "factorial(5) = " << factorial(5) << '\n';
    std::cout << "factorial(10) = " << factorial(10) << '\n';

    int runtime = 7;
    std::cout << "运行期参数 square(7) = " << square(runtime)
              << "（constexpr 函数也可在运行期调用）\n";
    return 0;
}

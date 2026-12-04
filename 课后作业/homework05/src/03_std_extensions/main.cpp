// 基础题 4：C++14 / C++17 的 constexpr 扩展实测
// 本机 GCC 8.1 只支持到 C++17；C++20 的标准写法见 README 与 04_cpp20_compile_error。
#include <array>
#include <iostream>
#include <type_traits>

// --- C++14：函数体可有局部变量、循环、多个 return ---
constexpr int sum_to(int n) {
    int sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += i;
    }
    return sum;
}

// --- C++14：constexpr 变量也能用循环的结果初始化 ---
constexpr int sum100 = sum_to(100);

// --- C++17：constexpr lambda ---
constexpr int lambda_value = [](int x) { return x * x + 1; }(6);

// --- C++17：if constexpr 在编译期裁剪分支 ---
template <typename T>
constexpr int type_kind(T) {
    if constexpr (std::is_integral<T>::value) {
        return 1;  // 整数
    } else if constexpr (std::is_floating_point<T>::value) {
        return 2;  // 浮点
    } else {
        return 3;  // 其他
    }
}

// --- C++17：constexpr static 数据成员隐式 inline，类内直接给初值 ---
struct BuildInfo {
    static constexpr int year = 2017;
    static constexpr const char* name = "C++17";
};

// --- C++17：std::array 的 constexpr 构造与下标访问 ---
constexpr std::array<int, 5> make_array() {
    return std::array<int, 5>{1, 2, 3, 4, 5};
}
constexpr auto squares = [] {
    std::array<int, 5> a{};
    for (int i = 0; i < 5; ++i) {
        a[i] = (i + 1) * (i + 1);
    }
    return a;
}();

static_assert(sum100 == 5050, "C++14 放宽的 constexpr 循环");
static_assert(lambda_value == 37, "C++17 constexpr lambda");
static_assert(type_kind(1) == 1 && type_kind(1.0) == 2, "C++17 if constexpr");
static_assert(BuildInfo::year == 2017, "C++17 inline static constexpr");
static_assert(make_array()[2] == 3, "C++17 constexpr std::array 下标");
static_assert(squares[4] == 25, "C++17 constexpr lambda 返回 std::array");

int main() {
    std::cout << "C++14 扩展：sum_to(100) = " << sum100 << '\n';
    std::cout << "C++17 constexpr lambda：(6*6+1) = " << lambda_value << '\n';
    std::cout << "C++17 if constexpr：int -> " << type_kind(1)
              << "，double -> " << type_kind(1.0) << '\n';
    std::cout << "C++17 inline 变量：" << BuildInfo::name << " / " << BuildInfo::year << '\n';

    std::cout << "C++17 constexpr std::array：";
    for (int v : make_array()) {
        std::cout << v << ' ';
    }
    std::cout << "\nC++17 constexpr lambda 生成平方表：";
    for (int v : squares) {
        std::cout << v << ' ';
    }
    std::cout << '\n';

    // 运行期调用同一个 constexpr 函数也完全合法
    int n = 0;
    std::cout << "输入 n，求 1..n 的和（运行期调用 constexpr 函数）：";
    if (std::cin >> n) {
        std::cout << "sum_to(" << n << ") = " << sum_to(n) << '\n';
    } else {
        std::cout << "（未输入，跳过）\n";
    }
    return 0;
}

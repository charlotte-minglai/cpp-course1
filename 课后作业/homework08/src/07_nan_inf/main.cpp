// 进阶题 4：捕获并输出 NaN / INF
// 用 volatile 阻止编译器把 0 做除数的表达式提前折叠，保证运行期产生 IEEE 特殊值。
#include <cmath>
#include <iostream>
#include <limits>

int main() {
    volatile double zero = 0.0;
    volatile double one = 1.0;
    volatile double neg_one = -1.0;

    double inf = one / zero;
    double neg_inf = neg_one / zero;
    double nan = zero / zero;

    std::cout << "1.0 / 0.0   = " << inf << '\n';
    std::cout << "-1.0 / 0.0  = " << neg_inf << '\n';
    std::cout << "0.0 / 0.0   = " << nan << '\n';

    std::cout << "\nstd::isinf(inf)     = " << std::isinf(inf) << '\n';
    std::cout << "std::isnan(nan)     = " << std::isnan(nan) << '\n';
    std::cout << "std::isfinite(inf)  = " << std::isfinite(inf) << '\n';

    std::cout << "\nNaN 的比较特性：\n";
    std::cout << "nan == nan          = " << (nan == nan) << '\n';
    std::cout << "nan != nan          = " << (nan != nan) << '\n';
    std::cout << "!(nan < 1) && !(nan >= 1) = "
              << (!(nan < 1) && !(nan >= 1)) << '\n';

    std::cout << "\n无穷运算：\n";
    std::cout << "inf + 1   = " << (inf + 1) << '\n';
    std::cout << "inf - inf = " << (inf - inf) << '\n';
    std::cout << "inf * 0   = " << (inf * zero) << '\n';
    std::cout << "1 / inf   = " << (1.0 / inf) << '\n';

    std::cout << "\nstd::numeric_limits：\n";
    std::cout << "infinity()   = " << std::numeric_limits<double>::infinity() << '\n';
    std::cout << "quiet_NaN()  = " << std::numeric_limits<double>::quiet_NaN() << '\n';
    std::cout << "has_infinity = " << std::numeric_limits<double>::has_infinity << '\n';

    // 安全判断：先查 NaN 再比较大小
    if (std::isnan(nan)) {
        std::cout << "\n检测到 NaN：不能参与大小比较，应先 std::isnan 判断。\n";
    }
    if (std::isinf(inf)) {
        std::cout << "检测到无穷大：可据此中止计算或报错。\n";
    }
    return 0;
}

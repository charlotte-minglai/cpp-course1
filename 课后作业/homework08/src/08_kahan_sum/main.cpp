// 挑战题 1：Kahan 求和减少浮点误差
// 对比：普通累加 vs Kahan 补偿求和，累加 1000 万个 0.1。
#include <iomanip>
#include <iostream>

int main() {
    const int n = 10000000;
    volatile double step = 0.1;  // volatile 防止常量折叠，模拟逐项读入
    double delta = step;

    // 朴素累加：每次加法都可能丢掉低位
    double naive = 0.0;
    for (int i = 0; i < n; ++i) {
        naive += delta;
    }

    // Kahan 求和：用 compensation 保存被舍去的低位
    double sum = 0.0;
    double compensation = 0.0;
    for (int i = 0; i < n; ++i) {
        double y = delta - compensation;
        double t = sum + y;
        compensation = (t - sum) - y;
        sum = t;
    }

    double exact = 0.1 * n;  // 数学上应为 1000000
    std::cout << std::setprecision(17);
    std::cout << "累加次数        = " << n << '\n';
    std::cout << "数学期望        = " << exact << '\n';
    std::cout << "朴素累加结果    = " << naive << '\n';
    std::cout << "Kahan 求和结果  = " << sum << '\n';
    std::cout << "朴素误差        = " << naive - exact << '\n';
    std::cout << "Kahan 误差      = " << sum - exact << '\n';

    // 经典小例子：1e16 + 1 - 1e16，朴素加法把 1 吃掉
    double big = 1e16;
    double small = 1.0;
    double naive2 = (big + small) - big;
    double y = small;
    double s = big;
    double c = 0.0;
    double t = s + y;
    c = (t - s) - y;
    s = t;
    // Kahan 的补偿量 c 是误差的相反数，真值 ≈ 和 - c
    double kahan2 = (s - big) - c;
    std::cout << "\n经典例子 (1e16 + 1) - 1e16：\n";
    std::cout << "朴素结果  = " << naive2 << '\n';
    std::cout << "Kahan 补偿 = " << kahan2 << '\n';
    return 0;
}

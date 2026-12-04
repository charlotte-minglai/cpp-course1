// 基础题 4：比较 0.1 + 0.2 == 0.3
// 二进制浮点无法精确表示 0.1、0.2、0.3，直接 == 比较通常为假。
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

int main() {
    double a = 0.1;
    double b = 0.2;
    double c = 0.3;
    double sum = a + b;

    std::cout << std::setprecision(17);
    std::cout << "0.1        = " << a << '\n';
    std::cout << "0.2        = " << b << '\n';
    std::cout << "0.1 + 0.2  = " << sum << '\n';
    std::cout << "0.3        = " << c << '\n';
    std::cout << "0.1 + 0.2 == 0.3 ? " << (sum == c ? "true" : "false") << '\n';
    std::cout << "两者之差   = " << sum - c << '\n';

    const double eps = 1e-9;
    std::cout << "\n|(0.1+0.2) - 0.3| < 1e-9 ? "
              << (std::fabs(sum - c) < eps ? "true" : "false") << '\n';

    // 更稳妥的做法：相对误差 + 机器 epsilon
    double diff = std::fabs(sum - c);
    double scale = std::fmax(std::fabs(sum), std::fabs(c));
    bool close = diff <= std::numeric_limits<double>::epsilon() * scale * 4;
    std::cout << "按机器精度 eps*scale*4 判定：" << (close ? "相等" : "不相等") << '\n';

    // float 下误差更明显
    float fa = 0.1f;
    float fb = 0.2f;
    float fs = fa + fb;
    std::cout << std::setprecision(9);
    std::cout << "\nfloat: 0.1f + 0.2f = " << fs
              << "，0.3f = " << 0.3f
              << "，== ? " << (fs == 0.3f ? "true" : "false") << '\n';

    std::cout << std::setprecision(6);
    std::cout << "结论：浮点数不要用 ==，应判断差值是否小于允许误差。\n";
    return 0;
}

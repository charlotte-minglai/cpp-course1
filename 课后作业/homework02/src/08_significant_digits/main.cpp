// 控制 3 位有效数字：setprecision(3) 对 defaultfloat 表示“有效数字位数”，
// 对 fixed/scientific 表示“小数点后的位数”。
#include <iomanip>
#include <iostream>

int main() {
    const double values[] = {1234.567, 12.3456, 1.23456, 0.00123456,
                             0.0000123456};

    std::cout << "defaultfloat + setprecision(3)：3 位有效数字\n";
    std::cout << std::setprecision(3);
    for (double v : values) {
        std::cout << "  " << v << '\n';
    }

    std::cout << "\nscientific + setprecision(3)：小数点后 3 位\n";
    std::cout << std::scientific << std::setprecision(3);
    for (double v : values) {
        std::cout << "  " << v << '\n';
    }

    std::cout << "\nfixed + setprecision(3)：小数点后 3 位\n";
    std::cout << std::fixed << std::setprecision(3);
    for (double v : values) {
        std::cout << "  " << v << '\n';
    }

    std::cout << std::defaultfloat << std::setprecision(6);
    std::cout << "\n恢复默认精度 6：" << 1.23456789 << '\n';
    return 0;
}

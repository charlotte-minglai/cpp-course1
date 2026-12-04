// 基础题 3：九九乘法表
#include <iomanip>
#include <iostream>

int main() {
    std::cout << "完整的 9x9 乘法表：\n";
    for (int i = 1; i <= 9; ++i) {
        for (int j = 1; j <= 9; ++j) {
            std::cout << std::setw(2) << i << 'x' << j << '='
                      << std::setw(2) << i * j << ' ';
        }
        std::cout << '\n';
    }

    std::cout << "\n常见的下三角格式：\n";
    for (int i = 1; i <= 9; ++i) {
        for (int j = 1; j <= i; ++j) {
            std::cout << j << 'x' << i << '=' << std::setw(2) << i * j;
            if (j != i) {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
    }
    return 0;
}

// 输出 9x9 乘法表，用 setw 控制列宽，使每一列对齐。
#include <iomanip>
#include <iostream>

int main() {
    std::cout << "9x9 乘法表（下三角）\n";
    for (int i = 1; i <= 9; ++i) {
        for (int j = 1; j <= i; ++j) {
            std::cout << std::setw(2) << j << "x" << std::setw(2) << i << "="
                      << std::setw(3) << i * j << "  ";
        }
        std::cout << '\n';
    }
    return 0;
}

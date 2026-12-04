// 打印十进制、八进制、十六进制，使用 showbase / uppercase / setw 控制格式。
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    const int values[] = {0, 8, 15, 26, 255, 2025};

    std::cout << std::showbase << std::uppercase;
    std::cout << std::left << std::setw(12) << "decimal" << std::right
              << std::setw(12) << "octal" << std::setw(12) << "hex" << '\n';
    std::cout << std::string(36, '-') << '\n';

    for (int v : values) {
        std::cout << std::dec << std::setw(12) << v
                  << std::oct << std::setw(12) << v
                  << std::hex << std::setw(12) << v << '\n';
    }

    // 恢复默认格式，避免影响后续输出
    std::cout << std::dec << std::noshowbase << std::nouppercase;
    std::cout << "恢复十进制后：2025 = " << 2025 << '\n';
    return 0;
}

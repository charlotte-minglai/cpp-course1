// 固定小数 2 位的金额表：fixed + setprecision(2) + setw 对齐。
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    struct Item {
        std::string name;
        double amount;
    };

    const Item items[] = {
        {"textbook", 45.50},
        {"lab report", 12.35},
        {"printing", 0.80},
        {"total", 58.65},
    };

    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::left << std::setw(16) << "item"
              << std::right << std::setw(14) << "amount (CNY)" << '\n';
    std::cout << std::string(30, '-') << '\n';

    for (const Item& item : items) {
        std::cout << std::left << std::setw(16) << item.name
                  << std::right << std::setw(14) << item.amount << '\n';
    }

    std::cout << std::string(30, '-') << '\n';
    std::cout << std::left << std::setw(16) << "format"
              << std::right << std::setw(14) << "fixed, 2 decimals" << '\n';
    return 0;
}

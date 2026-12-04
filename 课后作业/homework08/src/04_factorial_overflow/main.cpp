// 进阶题 1：「35! 溢出」实验
// int 在 13! 溢出，unsigned long long 在 21! 溢出；35! 需要大整数。
// 程序同时给出朴素计算的错误结果和逐位相乘得到的正确结果。
#include <climits>
#include <iostream>
#include <string>

// 用十进制数组做精确阶乘，验证 35! 的真实值
std::string big_factorial(int n) {
    int digits[100] = {1};
    int len = 1;
    for (int i = 2; i <= n; ++i) {
        int carry = 0;
        for (int j = 0; j < len; ++j) {
            int cur = digits[j] * i + carry;
            digits[j] = cur % 10;
            carry = cur / 10;
        }
        while (carry > 0) {
            digits[len++] = carry % 10;
            carry /= 10;
        }
    }
    std::string s;
    for (int i = len - 1; i >= 0; --i) {
        s.push_back(static_cast<char>('0' + digits[i]));
    }
    return s;
}

int main() {
    std::cout << "== int 版本（32 位有符号）==\n";
    int fi = 1;
    for (int i = 1; i <= 15; ++i) {
        fi *= i;
        std::cout << i << "! = " << fi;
        if (i == 12) {
            std::cout << "  （12! = 479001600 仍正确）";
        }
        if (i == 13) {
            std::cout << "  （INT_MAX = " << INT_MAX << "，此处已溢出）";
        }
        std::cout << '\n';
    }

    std::cout << "\n== unsigned long long 版本（64 位）==\n";
    unsigned long long fu = 1;
    for (int i = 1; i <= 25; ++i) {
        fu *= static_cast<unsigned long long>(i);
        if (i >= 20 && i <= 22) {
            std::cout << i << "! = " << fu << '\n';
        }
    }
    std::cout << "20! 的精确值 = " << big_factorial(20) << '\n';
    std::cout << "21! 的精确值 = " << big_factorial(21)
              << "（已超过 2^64-1 = 18446744073709551615）\n";

    std::cout << "\n== 35! 的正确值（逐位数组计算）==\n";
    std::cout << "35! = " << big_factorial(35) << '\n';
    std::cout << "35! 的位数 = " << big_factorial(35).size() << '\n';

    std::cout << "\n== double 近似 ==\n";
    double fd = 1.0;
    for (int i = 1; i <= 35; ++i) {
        fd *= i;
    }
    std::cout.precision(17);
    std::cout << "35!（double）≈ " << fd << "（只有约 15~16 位有效数字）\n";
    return 0;
}

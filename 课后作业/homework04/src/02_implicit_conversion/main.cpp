// L2 隐式类型转换：展示 5 类常见的自动转换及其风险。
#include <iomanip>
#include <iostream>

int main() {
    // 1. int -> double：精度提升，不会丢数据
    int i = 7;
    double d = i;
    std::cout << "1) int " << i << " -> double " << d << '\n';

    // 2. double -> int：小数部分被截断
    double pi = 3.14159;
    int n = pi;
    std::cout << "2) double " << pi << " -> int " << n
              << " (fraction lost)\n";

    // 3. char -> int：取字符编码
    char c = 'A';
    int code = c;
    std::cout << "3) char '" << c << "' -> int " << code << '\n';

    // 4. int -> bool：非零为 true，零为 false
    bool b1 = 42;
    bool b2 = 0;
    std::cout << "4) int 42 -> bool " << std::boolalpha << b1
              << ", int 0 -> bool " << b2 << std::noboolalpha << '\n';

    // 5. 有符号 -> 无符号：负数按模 2^32 解释
    int neg = -1;
    unsigned int u = neg;
    std::cout << "5) int " << neg << " -> unsigned int " << u << '\n';

    // 6. 算术转换：int/int 与 int/double
    int a = 3;
    int b = 2;
    double r1 = a / b;
    double r2 = a / 2.0;
    std::cout << "6) 3 / 2 = " << r1 << ", 3 / 2.0 = " << r2 << '\n';

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "summary: implicit conversion happens silently; "
                 "narrowing may lose data.\n";
    return 0;
}

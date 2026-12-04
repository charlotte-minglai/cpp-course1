// 用 inline 改写 max / min / gcd，并验证结果
#include <iostream>

// 内联函数：函数体短小、调用频繁，适合作为 inline 候选
inline int imax(int a, int b) {
    return a > b ? a : b;
}

inline int imin(int a, int b) {
    return a < b ? a : b;
}

// 欧几里得算法求最大公约数，先取绝对值以支持负数
inline int igcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    std::cout << "imax(3, 7)      = " << imax(3, 7) << '\n';
    std::cout << "imin(3, 7)      = " << imin(3, 7) << '\n';
    std::cout << "imax(-5, -9)    = " << imax(-5, -9) << '\n';
    std::cout << "imin(-5, -9)    = " << imin(-5, -9) << '\n';
    std::cout << "igcd(1071, 462) = " << igcd(1071, 462) << '\n';
    std::cout << "igcd(48, 18)    = " << igcd(48, 18) << '\n';
    std::cout << "igcd(17, 5)     = " << igcd(17, 5) << '\n';
    std::cout << "igcd(-48, 18)   = " << igcd(-48, 18) << '\n';
    return 0;
}

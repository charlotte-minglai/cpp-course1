// 演示条件编译：#ifdef / #ifndef / #if defined 的常见用途。
#include <iostream>

#define DEBUG 1
#define VERSION 2

int main() {
#ifdef DEBUG
    std::cout << "[DEBUG] 调试版本，输出详细日志\n";
#endif

#ifndef NDEBUG
    std::cout << "[检查] 未定义 NDEBUG，断言/调试代码生效\n";
#else
    std::cout << "[检查] 已定义 NDEBUG，发布模式\n";
#endif

#if VERSION >= 2
    std::cout << "[版本] 使用 VERSION 2 的新算法\n";
#else
    std::cout << "[版本] 使用 VERSION 1 的旧算法\n";
#endif

#if defined(_WIN32) || defined(WIN32)
    std::cout << "[平台] Windows\n";
#elif defined(__linux__)
    std::cout << "[平台] Linux\n";
#else
    std::cout << "[平台] 其他系统\n";
#endif

    int total = 0;
    for (int i = 1; i <= 5; ++i) {
        total += i;
#ifdef DEBUG
        std::cout << "  i=" << i << "，累计=" << total << '\n';
#endif
    }
    std::cout << "1..5 之和 = " << total << '\n';
    return 0;
}

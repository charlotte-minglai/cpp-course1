// 平台与字宽验证：同一份源码在 Windows/MinGW 与 Linux/x86-64 上
// 的预定义宏、long 宽度、指针宽度可能不同。
#include <iostream>
#include <climits>
#include <cstddef>

int main() {
    std::cout << "=== compiler ===\n";
#if defined(__GNUC__)
    std::cout << "GCC " << __GNUC__ << '.' << __GNUC_MINOR__ << '.'
              << __GNUC_PATCHLEVEL__ << '\n';
#endif
#if defined(_MSC_VER)
    std::cout << "MSVC " << _MSC_VER << '\n';
#endif

    std::cout << "\n=== platform macros ===\n";
#if defined(_WIN32)
    std::cout << "_WIN32 is defined\n";
#endif
#if defined(__linux__)
    std::cout << "__linux__ is defined\n";
#endif
#if defined(__x86_64__)
    std::cout << "__x86_64__ is defined\n";
#endif
#if defined(__aarch64__)
    std::cout << "__aarch64__ is defined\n";
#endif
    std::cout << "__cplusplus = " << __cplusplus << '\n';

    std::cout << "\n=== type width ===\n";
    std::cout << "CHAR_BIT                 = " << CHAR_BIT << '\n';
    std::cout << "sizeof(short)            = " << sizeof(short) << '\n';
    std::cout << "sizeof(int)              = " << sizeof(int) << '\n';
    std::cout << "sizeof(long)             = " << sizeof(long) << '\n';
    std::cout << "sizeof(long long)        = " << sizeof(long long) << '\n';
    std::cout << "sizeof(void*)            = " << sizeof(void*) << '\n';
    std::cout << "sizeof(std::size_t)      = " << sizeof(std::size_t) << '\n';
    std::cout << "sizeof(long double)      = " << sizeof(long double) << '\n';

    std::cout << "\n=== data model hint ===\n";
    std::cout << "sizeof(long) == sizeof(void*)? "
              << (sizeof(long) == sizeof(void*) ? "yes" : "no") << '\n';
    std::cout << "Windows x64 通常为 LLP64（long 4 字节），"
                 "Linux x64 通常为 LP64（long 8 字节）。\n";
    return 0;
}

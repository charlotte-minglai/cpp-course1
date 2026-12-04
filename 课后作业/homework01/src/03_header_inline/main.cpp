// 验证头文件中的 inline 函数可以被多个翻译单元同时使用：
// 1) 链接不报 multiple definition；
// 2) 两个翻译单元取到的函数地址相同。
#include <iostream>
#include "inline_math.h"

int use_a(int a, int b);
int use_b(int a, int b);
const void* imax_address_a();
const void* imax_address_b();

int main() {
    std::cout << "use_a(12, 8) = " << use_a(12, 8) << '\n';
    std::cout << "use_b(12, 8) = " << use_b(12, 8) << '\n';

    const void* pa = imax_address_a();
    const void* pb = imax_address_b();
    std::cout << "imax address in A = " << pa << '\n';
    std::cout << "imax address in B = " << pb << '\n';
    std::cout << "same address      = " << (pa == pb ? "yes" : "no") << '\n';
    return 0;
}

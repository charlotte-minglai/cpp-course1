#include "factorial.h"

#include <iostream>

// 编译期断言：如果 Factorial<0> 或 Factorial<6> 算错，编译直接失败
static_assert(Factorial<0>::VALUE == 1, "0! should be 1");
static_assert(Factorial<6>::VALUE == 720, "6! should be 720");

// 用编译期常量作为数组长度：长度在编译期就确定，不需要运行期计算
static int table[Factorial<6>::VALUE];

int main() {
    std::cout << "进阶题 3：Factorial<N> 模板元编程验证\n\n";

    std::cout << "0!  = " << Factorial<0>::VALUE << '\n';
    std::cout << "1!  = " << Factorial<1>::VALUE << '\n';
    std::cout << "2!  = " << Factorial<2>::VALUE << '\n';
    std::cout << "3!  = " << Factorial<3>::VALUE << '\n';
    std::cout << "4!  = " << Factorial<4>::VALUE << '\n';
    std::cout << "5!  = " << Factorial<5>::VALUE << '\n';
    std::cout << "6!  = " << Factorial<6>::VALUE << '\n';
    std::cout << "10! = " << Factorial<10>::VALUE << '\n';

    std::cout << "\nstatic_assert(Factorial<6>::VALUE == 720) 已通过。\n";
    std::cout << "用 Factorial<6>::VALUE 声明静态数组 table[720]：\n";
    std::cout << "  sizeof(table) = " << sizeof(table) << " 字节\n";
    std::cout << "  sizeof(table) / sizeof(table[0]) = "
              << sizeof(table) / sizeof(table[0]) << " 个 int\n";

    // 数组确实可用：填入前 10 个位置并读回
    for (int i = 0; i < 10; ++i) {
        table[i] = i * i;
    }
    std::cout << "  table[0..9] = ";
    for (int i = 0; i < 10; ++i) {
        std::cout << table[i] << (i == 9 ? '\n' : ' ');
    }

    std::cout << "\n说明：VALUE 是 static constexpr，在编译期就能算出，\n"
                 "所以可以直接当数组长度、模板实参或 static_assert 的条件使用，\n"
                 "运行期没有任何递归调用开销。\n";
    return 0;
}

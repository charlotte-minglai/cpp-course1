// 基础题 3：const 与 constexpr 对比
#include <array>
#include <iostream>

int read_from_runtime() {  // 模拟“只有运行时才知道”的值
    return 42;
}

// constexpr 也可以修饰函数：参数为常量表达式时，函数在编译期求值
constexpr int square(int x) {
    return x * x;
}

int main() {
    // 1. const + 字面量初始化：既是只读，也是常量表达式
    const int a = 10;
    std::array<int, a> arr1{};  // 可以当模板实参
    static_assert(a == 10, "a 由字面量初始化，是常量表达式");

    // 2. constexpr：强制要求编译期可求值
    constexpr int b = 20;
    static_assert(b == 20, "b 一定是常量表达式");
    std::array<int, b> arr2{};
    static_assert(square(b) == 400, "constexpr 函数在编译期求值");

    // 3. const + 运行时值初始化：只读，但不是常量表达式
    const int c = read_from_runtime();
    // std::array<int, c> arr3{};  // 若取消注释：编译错误，c 不是常量表达式
    // int arr3[c];                // GCC 允许变长数组，但这不是标准 C++ 的常量表达式用法
    std::cout << "a = " << a << "（const + 字面量，可用于模板实参）\n";
    std::cout << "b = " << b << "（constexpr，强制编译期）\n";
    std::cout << "c = " << c << "（const + 运行时函数返回值，不能用于模板实参）\n";
    std::cout << "square(b) = " << square(b) << '\n';
    std::cout << "arr1.size() = " << arr1.size()
              << "，arr2.size() = " << arr2.size() << '\n';

    // 4. 指针层面的区别
    static const int s = 5;
    constexpr const int* cp = &s;   // 地址本身是编译期常量
    const int* p1 = &a;             // 指向常量的指针：不能改 *p1，能改 p1
    int x = 1;
    int* const p2 = &x;             // 常量指针：不能改 p2，能改 *p2
    const int* const p3 = &a;       // 两者都不能改
    *p2 = 7;
    std::cout << "\n*cp = " << *cp << "，*p1 = " << *p1
              << "，*p2 = " << *p2 << "，*p3 = " << *p3 << '\n';

    // 5. constexpr 变量一定 const；反过来 const 变量不一定是常量表达式
    constexpr int d = 3 + 4;        // 编译期算好，等价于 const int d = 7
    static_assert(d == 7, "d 是编译期常量");
    std::cout << "d = " << d << "（编译器直接折叠为 7）\n";
    return 0;
}

// 基础题 2：sizeof 至少 5 个类型
// sizeof 是编译期运算符（不是函数），返回以字节为单位的对象/类型大小。
#include <cstddef>
#include <iostream>
#include <string>

int main() {
    std::cout << "类型                 sizeof（字节）\n";
    std::cout << "bool                 " << sizeof(bool) << '\n';
    std::cout << "char                 " << sizeof(char) << '\n';
    std::cout << "short                " << sizeof(short) << '\n';
    std::cout << "int                  " << sizeof(int) << '\n';
    std::cout << "long                 " << sizeof(long) << '\n';
    std::cout << "long long            " << sizeof(long long) << '\n';
    std::cout << "float                " << sizeof(float) << '\n';
    std::cout << "double               " << sizeof(double) << '\n';
    std::cout << "long double          " << sizeof(long double) << '\n';
    std::cout << "int*（64 位指针）    " << sizeof(int*) << '\n';
    std::cout << "std::size_t          " << sizeof(std::size_t) << '\n';
    std::cout << "std::string（本机）  " << sizeof(std::string) << '\n';

    int arr[10];
    std::cout << "\nint[10] 的大小 = " << sizeof(arr) << " 字节，"
              << "元素个数 = sizeof(arr)/sizeof(arr[0]) = "
              << sizeof(arr) / sizeof(arr[0]) << '\n';

    long double ld = 1.0L;
    std::cout << "sizeof 表达式 sizeof(ld) = " << sizeof ld
              << "，sizeof(1 + 2.0) = " << sizeof(1 + 2.0) << "（double）\n";

    int x = 7;
    std::cout << "sizeof(x) = " << sizeof(x) << "，sizeof x = " << sizeof x
              << "，sizeof(int) = " << sizeof(int) << '\n';
    std::size_t size_with_side_effect = sizeof(x++);  // 操作数不会被求值
    std::cout << "对变量求 sizeof 不产生求值：sizeof(x++) = " << size_with_side_effect
              << "，之后 x 仍为 " << x << '\n';
    return 0;
}

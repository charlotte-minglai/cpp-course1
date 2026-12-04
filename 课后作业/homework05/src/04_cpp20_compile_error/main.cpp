// 基础题 4 的对照实验：C++20 才有的 consteval / std::is_constant_evaluated
// 本机 GCC 8.1 不支持 -std=c++20，本文件故意无法编译，仅用于记录真实报错。
// 具体报错见同目录 说明.md，不参与统一编译。
#include <iostream>
#include <type_traits>

// C++20：consteval 强制“只能在编译期求值”
consteval int twice(int x) {
    return x * 2;
}

// C++20：std::is_constant_evaluated 判断当前是否处于常量求值
constexpr int demo(int x) {
    if (std::is_constant_evaluated()) {
        return x + 1;
    }
    return x - 1;
}

int main() {
    constexpr int a = twice(21);
    int runtime = 21;
    std::cout << "twice(21) = " << a << '\n';
    // consteval 函数不能用运行期实参调用：
    // std::cout << twice(runtime) << '\n';  // C++20 下编译错误
    std::cout << "demo = " << demo(10) << '\n';
    return 0;
}

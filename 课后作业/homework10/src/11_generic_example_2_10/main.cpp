// 把教材例 2-10 的“同算法多类型重载”升级为函数模板
#include <iostream>
#include <string>
#include <type_traits>

// 原例写法：每种类型写一遍
int maxInt(int a, int b) { return a > b ? a : b; }
double maxDouble(double a, double b) { return a > b ? a : b; }
char maxChar(char a, char b) { return a > b ? a : b; }

// 升级为函数模板：一份代码适用于所有支持 > 的类型
template <typename T>
T maxValue(T a, T b) {
    return a > b ? a : b;
}

// 两个参数类型不同时，用 common_type 统一返回类型
template <typename T, typename U>
typename std::common_type<T, U>::type maxMixed(T a, U b) {
    typedef typename std::common_type<T, U>::type R;
    R x = static_cast<R>(a);
    R y = static_cast<R>(b);
    return x > y ? x : y;
}

int main() {
    std::cout << "原重载版本：\n";
    std::cout << "  maxInt(3, 7)       = " << maxInt(3, 7) << "\n";
    std::cout << "  maxDouble(2.5, 1.5)= " << maxDouble(2.5, 1.5) << "\n";
    std::cout << "  maxChar('a', 'z')  = " << maxChar('a', 'z') << "\n";

    std::cout << "模板版本：\n";
    std::cout << "  maxValue(3, 7)     = " << maxValue(3, 7) << "\n";
    std::cout << "  maxValue(2.5, 1.5) = " << maxValue(2.5, 1.5) << "\n";
    std::cout << "  maxValue('a', 'z') = " << maxValue('a', 'z') << "\n";
    std::cout << "  maxValue(string)   = "
              << maxValue(std::string("apple"), std::string("banana")) << "\n";

    std::cout << "类型不同时使用两个类型参数：\n";
    std::cout << "  maxMixed(3, 4.5)   = " << maxMixed(3, 4.5)
              << "（返回 double）\n";
    std::cout << "  maxMixed(10, 2.5)  = " << maxMixed(10, 2.5)
              << "（返回 double）\n";

    std::cout << "注意：maxValue(3, 4.5) 无法推导出唯一的 T，会编译失败；"
                 "需要显式写 maxValue<double>(3, 4.5) 或改用 maxMixed。\n";
    return 0;
}

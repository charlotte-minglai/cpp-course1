// 把 L1 的 max/min/swap/factorial 升级为函数模板
#include <iostream>
#include <string>
#include <type_traits>

template <typename T>
T maxOf(T a, T b) {
    return a > b ? a : b;
}

template <typename T>
T minOf(T a, T b) {
    return a < b ? a : b;
}

template <typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

template <typename T>
T factorial(T n) {
    T result = 1;
    for (T i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

template <typename T, typename U>
typename std::common_type<T, U>::type maxMixed(T a, U b) {
    typedef typename std::common_type<T, U>::type R;
    R x = static_cast<R>(a);
    R y = static_cast<R>(b);
    return x > y ? x : y;
}

int main() {
    std::cout << "maxOf(3, 7) = " << maxOf(3, 7)
              << "，maxOf(2.5, 1.5) = " << maxOf(2.5, 1.5) << "\n";
    std::cout << "maxOf(string) = "
              << maxOf(std::string("apple"), std::string("banana")) << "\n";
    std::cout << "minOf(3, 7) = " << minOf(3, 7) << "\n";

    int a = 3, b = 8;
    swapValues(a, b);
    std::cout << "swap int 后：a = " << a << "，b = " << b << "\n";

    std::string s1 = "left", s2 = "right";
    swapValues(s1, s2);
    std::cout << "swap string 后：s1 = " << s1 << "，s2 = " << s2 << "\n";

    std::cout << "factorial<unsigned long long>(20) = "
              << factorial<unsigned long long>(20) << "\n";
    std::cout << "factorial<int>(10) = " << factorial<int>(10) << "\n";
    std::cout << "maxMixed(3, 4.5) = " << maxMixed(3, 4.5)
              << "（公共类型为 double）\n";

    std::cout << "模板要求 T 支持 >、<、拷贝和循环比较；自定义类型需要提供相应运算符。\n";
    return 0;
}

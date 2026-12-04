// 用 decltype 取得 lambda 的闭包类型
#include <functional>
#include <iostream>
#include <type_traits>

int main() {
    auto add = [](int a, int b) { return a + b; };

    // decltype(add) 就是该 lambda 表达式产生的唯一闭包类类型
    decltype(add) addCopy = add;             // 用同类型再定义一个对象
    const auto& addRef = add;                // 也可以引用

    auto mul = [](int a, int b) { return a * b; };

    // 每个 lambda 表达式的类型都是独一无二的，add 与 mul 类型不同
    static_assert(!std::is_same<decltype(add), decltype(mul)>::value,
                  "两个 lambda 的闭包类型应不同");
    static_assert(std::is_same<decltype(add), decltype(addCopy)>::value,
                  "decltype(add) 与 addCopy 类型相同");
    static_assert(std::is_copy_constructible<decltype(add)>::value,
                  "闭包类型可拷贝构造");

    std::cout << "add(2, 3)      = " << add(2, 3) << "\n";
    std::cout << "addCopy(4, 5)  = " << addCopy(4, 5) << "\n";
    std::cout << "addRef(6, 7)   = " << addRef(6, 7) << "\n";
    std::cout << "mul(2, 3)      = " << mul(2, 3) << "\n";

    // 需要明确写出类型时，通常用 std::function 擦除闭包类型
    std::function<int(int, int)> f = add;
    std::cout << "std::function 包装后 f(8, 9) = " << f(8, 9) << "\n";

    std::cout << "sizeof(add) = " << sizeof(add)
              << "（无捕获的 lambda 通常占 1 字节）\n";
    std::cout << "C++20 起无捕获 lambda 可默认构造：decltype(add) another; "
                 "但本机 GCC 8.1 只支持 C++17，不能这样写。\n";
    return 0;
}

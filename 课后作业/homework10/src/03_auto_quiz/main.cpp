// auto 类型推断 5 题：先预测，再用编译期断言和运行输出验证
#include <iostream>
#include <initializer_list>
#include <type_traits>

template <typename T>
const char* typeName() { return "其他类型"; }
template <>
const char* typeName<int>() { return "int"; }
template <>
const char* typeName<float>() { return "float"; }
template <>
const char* typeName<const int&>() { return "const int&"; }
template <>
const char* typeName<int*>() { return "int*"; }
template <>
const char* typeName<std::initializer_list<int>>() { return "std::initializer_list<int>"; }

int main() {
    // 第 1 题
    auto a = 10;
    static_assert(std::is_same<decltype(a), int>::value, "a 应为 int");

    // 第 2 题
    auto b = 3.14f;
    static_assert(std::is_same<decltype(b), float>::value, "b 应为 float");

    // 第 3 题：auto 会丢弃顶层 const；auto& 保留 const
    const int ci = 7;
    auto c = ci;
    auto& d = ci;
    static_assert(std::is_same<decltype(c), int>::value, "c 应为 int");
    static_assert(std::is_same<decltype(d), const int&>::value, "d 应为 const int&");

    // 第 4 题：数组在 auto 推断中退化为指针
    int arr[3] = {1, 2, 3};
    auto p = arr;
    static_assert(std::is_same<decltype(p), int*>::value, "p 应为 int*");

    // 第 5 题：花括号初始化列表推成 initializer_list
    auto lst = {1, 2, 3};
    static_assert(std::is_same<decltype(lst), std::initializer_list<int>>::value,
                  "lst 应为 initializer_list<int>");

    std::cout << "1) auto a = 10           -> " << typeName<decltype(a)>()
              << "，值 " << a << "\n";
    std::cout << "2) auto b = 3.14f        -> " << typeName<decltype(b)>()
              << "，值 " << b << "\n";
    std::cout << "3) auto c = ci           -> " << typeName<decltype(c)>()
              << "，值 " << c << "\n";
    std::cout << "   auto& d = ci          -> " << typeName<decltype(d)>()
              << "，值 " << d << "\n";
    std::cout << "4) auto p = arr          -> " << typeName<decltype(p)>()
              << "，*p = " << *p << "\n";
    std::cout << "5) auto lst = {1,2,3}    -> " << typeName<decltype(lst)>()
              << "，元素个数 " << lst.size() << "\n";
    return 0;
}

// 解释 5 段代码的输出类型，并用 static_assert 验证
#include <iostream>
#include <type_traits>

template <typename T>
const char* typeName() { return "其他类型"; }
template <>
const char* typeName<int>() { return "int"; }
template <>
const char* typeName<double>() { return "double"; }
template <>
const char* typeName<int&>() { return "int&"; }
template <>
const char* typeName<const int&>() { return "const int&"; }

int main() {
    // 第 1 段：整数字面量
    auto a = 5;
    static_assert(std::is_same<decltype(a), int>::value, "a 是 int");

    // 第 2 段：整数除法，结果仍是整数
    auto b = 5 / 2;
    static_assert(std::is_same<decltype(b), int>::value, "b 是 int");

    // 第 3 段：有一个 double 操作数，按 usual arithmetic conversions 提升
    auto c = 5 / 2.0;
    static_assert(std::is_same<decltype(c), double>::value, "c 是 double");

    // 第 4 段：括号使表达式成为左值，decltype 得到引用
    decltype((a)) d = a;
    static_assert(std::is_same<decltype(d), int&>::value, "d 是 int&");

    // 第 5 段：const auto& 绑定到临时值，生命周期延长
    const auto& e = a * 2;
    static_assert(std::is_same<decltype(e), const int&>::value, "e 是 const int&");

    d = 50;   // 通过引用改 a
    int aBefore = 5;   // 记录第 1 段代码执行时 a 的初值

    std::cout << "1) auto a = 5;            a 的类型 = " << typeName<decltype(a)>()
              << "，初值 = " << aBefore << "\n";
    std::cout << "2) auto b = 5 / 2;        b 的类型 = " << typeName<decltype(b)>()
              << "，值 = " << b << "（整数除法）\n";
    std::cout << "3) auto c = 5 / 2.0;      c 的类型 = " << typeName<decltype(c)>()
              << "，值 = " << c << "\n";
    std::cout << "4) decltype((a)) d = a;   d 的类型 = " << typeName<decltype(d)>()
              << "，d = " << d << "，a = " << a << "\n";
    std::cout << "5) const auto& e = a*2;   e 的类型 = " << typeName<decltype(e)>()
              << "，值 = " << e << "\n";
    return 0;
}

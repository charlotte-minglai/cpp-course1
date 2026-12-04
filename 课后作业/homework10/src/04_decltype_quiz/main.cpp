// decltype 推断 5 题：重点区分 decltype(x) 与 decltype((x))
#include <iostream>
#include <type_traits>

template <typename T>
const char* typeName() { return "其他类型"; }
template <>
const char* typeName<int>() { return "int"; }
template <>
const char* typeName<int&>() { return "int&"; }
template <>
const char* typeName<const int>() { return "const int"; }

int f();          // 返回 int，只有声明
int& g();         // 返回 int&，只有声明

struct S {
    int m;
};

int main() {
    int x = 42;
    const int cx = 7;
    S s{5};

    // 1. 未加括号的变量名：得到变量的声明类型
    decltype(x) a = x;
    static_assert(std::is_same<decltype(a), int>::value, "a 应为 int");

    // 2. 加括号后成为左值表达式：得到引用
    decltype((x)) b = x;
    b = 100;                     // 修改 b 就是修改 x
    static_assert(std::is_same<decltype(b), int&>::value, "b 应为 int&");

    // 3. const 变量：保留 const
    decltype(cx) c = cx;
    static_assert(std::is_same<decltype(c), const int>::value, "c 应为 const int");

    // 4. 函数调用表达式：只看返回类型，不会真的调用函数
    decltype(f()) d = 9;
    static_assert(std::is_same<decltype(d), int>::value, "d 应为 int");

    // 5. 返回引用的函数调用：得到引用
    decltype(g()) e = x;
    static_assert(std::is_same<decltype(e), int&>::value, "e 应为 int&");

    // 补充：成员访问的括号规则与变量相同
    static_assert(std::is_same<decltype(s.m), int>::value, "s.m 应为 int");
    static_assert(std::is_same<decltype((s.m)), int&>::value, "(s.m) 应为 int&");

    std::cout << "1) decltype(x)      -> " << typeName<decltype(a)>() << "，a = " << a << "\n";
    std::cout << "2) decltype((x))    -> " << typeName<decltype(b)>() << "，b = " << b << "\n";
    std::cout << "3) decltype(cx)     -> " << typeName<decltype(c)>() << "，c = " << c << "\n";
    std::cout << "4) decltype(f())    -> " << typeName<decltype(d)>() << "，d = " << d << "\n";
    std::cout << "5) decltype(g())    -> " << typeName<decltype(e)>() << "，e = " << e << "\n";
    std::cout << "s.m = " << s.m << "，decltype(s.m) 是 int，decltype((s.m)) 是 int&\n";
    std::cout << "最后 x = " << x << "（通过 b 改成 100）\n";
    return 0;
}

// 进阶题 ⑤：名字隐藏（hiding）与重载（overload）的区别
#include <iostream>

using namespace std;

// ---------- 重载：同一作用域内，同名不同参数 ----------
void print(int x)         { cout << "print(int)         : " << x << endl; }
void print(double x)      { cout << "print(double)      : " << x << endl; }
void print(const char *s) { cout << "print(const char*) : " << s << endl; }

class Base {
public:
    void f()                { cout << "Base::f()" << endl; }
    void f(int x)           { cout << "Base::f(int) : " << x << endl; }
    void f(const char *s)   { cout << "Base::f(const char*) : " << s << endl; }
};

class Derived : public Base {
public:
    // 与基类 f 同名，参数不同。它不会与 Base::f 构成重载，
    // 而是把基类所有名为 f 的版本全部隐藏。
    void f(double x) { cout << "Derived::f(double) : " << x << endl; }
};

int main() {
    cout << "=== overload: same scope ===" << endl;
    print(10);
    print(3.14);
    print("hello");

    cout << "\n=== hiding: derived scope hides all Base::f ===" << endl;
    Derived d;
    d.f(3.14);          // 精确匹配 Derived::f(double)
    d.f(10);            // int 转 double，仍调用 Derived::f(double)；Base::f(int) 被隐藏
    // d.f();           // 编译错误：Base::f() 被隐藏，Derived 中没有零参数版本
    // d.f("hi");       // 编译错误：Base::f(const char*) 被隐藏，
                            // 且 const char* 不能转 double

    cout << "\n=== explicitly qualify to reach hidden base versions ===" << endl;
    d.Base::f();
    d.Base::f(10);
    d.Base::f("hi");

    cout << "\nIf Derived wrote 'using Base::f;', all Base::f overloads\n"
            "would re-enter the derived scope and overload with f(double)." << endl;
    return 0;
}

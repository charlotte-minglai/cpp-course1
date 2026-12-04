// 基础题 ①：用作用域分辨符访问 Base2 版本的 fun()
// 基础来自教材例 7-6：两个基类与派生类都有同名成员 var/fun。
#include <iostream>

using namespace std;

class Base1 {
public:
    int var = 10;
    void fun() { cout << "Member of Base1, var=" << var << endl; }
};

class Base2 {
public:
    int var = 20;
    void fun() { cout << "Member of Base2, var=" << var << endl; }
};

class Derived : public Base1, public Base2 {
public:
    int var = 30;
    void fun() { cout << "Member of Derived, var=" << var << endl; }
};

int main() {
    Derived d;
    Derived *p = &d;

    cout << "=== unqualified: Derived's own members ===" << endl;
    d.var = 1;
    d.fun();                       // Derived::fun

    cout << "\n=== object + scope qualifier ===" << endl;
    d.Base1::var = 2;
    d.Base1::fun();                // Base1 版本
    d.Base2::var = 3;
    d.Base2::fun();                // Base2 版本（对象方式）

    cout << "\n=== pointer + scope qualifier ===" << endl;
    p->Base2::var = 4;
    p->Base2::fun();               // Base2 版本（指针方式）
    p->Base1::fun();

    cout << "\nthree independent var members:" << endl;
    cout << "d.Base1::var=" << d.Base1::var
         << ", d.Base2::var=" << d.Base2::var
         << ", d.var=" << d.var << endl;
    cout << "sizeof(Derived)=" << sizeof(Derived) << endl;
    return 0;
}

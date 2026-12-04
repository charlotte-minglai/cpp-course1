// 进阶题 ③：把例 7-7 改成虚基类版本，验证 d.var0 可以直接访问
// Base1、Base2 在第一级继承时用 virtual 声明 Base0 为虚基类，
// Derived 中只保留一份 Base0 子对象，var0/fun0 不再有二义性。
#include <iostream>

using namespace std;

class Base0 {
public:
    explicit Base0(int v = 0) : var0(v) {
        cout << "Base0 ctor, var0=" << var0 << endl;
    }
    int var0;
    void fun0() { cout << "Member of Base0, var0=" << var0 << endl; }
};

class Base1 : virtual public Base0 {
public:
    explicit Base1(int v = 1) : Base0(v), var1(v + 1) {
        cout << "Base1 ctor, var1=" << var1 << endl;
    }
    int var1;
};

class Base2 : virtual public Base0 {
public:
    explicit Base2(int v = 2) : Base0(v), var2(v + 2) {
        cout << "Base2 ctor, var2=" << var2 << endl;
    }
    int var2;
};

class Derived : public Base1, public Base2 {
public:
    explicit Derived(int v) : Base0(v), Base1(v), Base2(v), var(v + 3) {
        // 最远派生类负责构造虚基类 Base0；Base1/Base2 初始化列表中的 Base0(v) 被忽略
        cout << "Derived ctor, var=" << var << endl;
    }
    int var;
    void fun() { cout << "Member of Derived" << endl; }
};

int main() {
    cout << "=== constructing Derived d(1) ===" << endl;
    Derived d(1);
    cout << "sizeof(Derived)=" << sizeof(Derived)
         << ", sizeof(Base1)=" << sizeof(Base1)
         << ", sizeof(Base2)=" << sizeof(Base2) << endl;

    cout << "\n=== direct access to the only Base0 ===" << endl;
    d.var0 = 2;               // 不再需要 d.Base1::var0 / d.Base2::var0
    d.fun0();
    d.var1 = 3;
    d.var2 = 4;
    d.var = 5;
    d.fun();

    cout << "d.var0=" << d.var0 << ", d.var1=" << d.var1
         << ", d.var2=" << d.var2 << ", d.var=" << d.var << endl;
    cout << "address of d.var0=" << static_cast<const void *>(&d.var0) << endl;

    cout << "\n=== the virtual base is shared by both inheritance paths ===" << endl;
    Base0 &via1 = static_cast<Base1 &>(d);
    Base0 &via2 = static_cast<Base2 &>(d);
    cout << "&var0 via Base1=" << static_cast<const void *>(&via1.var0)
         << ", via Base2=" << static_cast<const void *>(&via2.var0) << endl;
    cout << "same object? " << (&via1.var0 == &via2.var0 ? "yes" : "no") << endl;
    return 0;
}

// 7-11：基类与派生类有同名成员函数 fn1、fn2
// 分别通过派生类对象、基类指针、派生类指针调用，观察静态绑定。
#include <iostream>
using namespace std;

class BaseClass {
public:
    void fn1() const { cout << "BaseClass::fn1()" << endl; }
    void fn2() const { cout << "BaseClass::fn2()" << endl; }
};

class DerivedClass : public BaseClass {
public:
    void fn1() const { cout << "DerivedClass::fn1()" << endl; }
    void fn2() const { cout << "DerivedClass::fn2()" << endl; }
};

int main()
{
    DerivedClass d;
    BaseClass *pb = &d;         // 基类指针指向派生类对象
    DerivedClass *pd = &d;      // 派生类指针

    cout << "通过派生类对象调用:" << endl;
    d.fn1();
    d.fn2();

    cout << "通过基类指针调用:" << endl;
    pb->fn1();
    pb->fn2();

    cout << "通过派生类指针调用:" << endl;
    pd->fn1();
    pd->fn2();

    cin.ignore();
    return 0;
}

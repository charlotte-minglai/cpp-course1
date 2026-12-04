// 基础题 ①：公有继承下类型兼容规则的三条表现
#include <iostream>

using namespace std;

class Base {
public:
    int b = 10;
    void showBase() const { cout << "Base::showBase, b=" << b << endl; }
};

class Derived : public Base {
public:
    int d = 20;
    void showDerived() const {
        cout << "Derived::showDerived, b=" << b << ", d=" << d << endl;
    }
};

int main() {
    Derived der;
    der.b = 1;
    der.d = 2;

    // 表现 1：派生类对象可以初始化基类对象（发生切片）
    Base obj = der;
    // 表现 2：派生类对象可以初始化基类引用
    Base &ref = der;
    // 表现 3：派生类对象的地址可以赋给基类指针
    Base *ptr = &der;

    cout << "=== rule 1: Base obj = der; ===" << endl;
    cout << "obj.b=" << obj.b << " (only the Base part is copied, d is lost)" << endl;
    cout << "sizeof(Base)=" << sizeof(Base)
         << ", sizeof(Derived)=" << sizeof(Derived) << endl;

    cout << "\n=== rule 2: Base& ref = der; ===" << endl;
    ref.b = 100;                 // 通过引用改的是 der 的基类子对象
    cout << "after ref.b=100: der.b=" << der.b
         << ", obj.b=" << obj.b << " (obj is an independent copy)" << endl;

    cout << "\n=== rule 3: Base* ptr = &der; ===" << endl;
    ptr->showBase();             // 通过基类指针只能访问基类成员
    // ptr->d;                   // 错误：Base* 看不到 Derived 新增成员
    // ptr->showDerived();       // 错误：同上

    cout << "\nthrough base name only Base members are visible." << endl;
    der.showDerived();           // 用派生类对象本身仍可访问全部成员
    return 0;
}

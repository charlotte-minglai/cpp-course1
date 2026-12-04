// 进阶题 ③：教材例 7-3 的完整复现（预测输出并上机验证）
// display() 不是虚函数，fun 的形参静态类型是 Base1*，
// 因此三次调用都在编译期绑定到 Base1::display()。
#include <iostream>

using namespace std;

class Base1 {
public:
    void display() const { cout << "Base1::display()" << endl; }
};

class Base2 : public Base1 {
public:
    void display() const { cout << "Base2::display()" << endl; }
};

class Derived : public Base2 {
public:
    void display() const { cout << "Derived::display()" << endl; }
};

void fun(Base1 *ptr) {
    ptr->display();        // 静态绑定：只看 ptr 的静态类型 Base1*
}

int main() {
    Base1 base1;
    Base2 base2;
    Derived derived;

    fun(&base1);           // 实参 Base1*
    fun(&base2);           // 派生类指针隐式转成 Base1*
    fun(&derived);         // 间接派生类指针同样转成 Base1*

    cout << "\nsizeof(Base1)=" << sizeof(Base1)
         << ", sizeof(Base2)=" << sizeof(Base2)
         << ", sizeof(Derived)=" << sizeof(Derived)
         << " (no vptr, no virtual function)" << endl;
    return 0;
}

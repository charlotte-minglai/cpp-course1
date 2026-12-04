// 问题2：如果基类只定义带参数的构造函数，会怎么样？
// 改正方法：在派生类构造函数的初始化列表中显式调用 Base(int)，
// 否则编译器找不到 Base::Base()，会报“no matching function”。
#include <iostream>
using namespace std;

class Base {
public:
    // Base()  { a = 0; }          // 只有带参构造，没有默认构造
    Base(int i) { a = i; }
protected:
    int a;
};

class Derived : public Base {
public:
    Derived() : Base(0) { b = 0; }
    Derived(int i) : Base(i) { b = i; }
    void Print() { cout << "a=" << a << ",b=" << b << endl; }
private:
    int b;
};

int main()
{
    Derived d1;
    Derived d2(12);

    cout << "d1: ";
    d1.Print();
    cout << "d2: ";
    d2.Print();

    cin.ignore();
    return 0;
}

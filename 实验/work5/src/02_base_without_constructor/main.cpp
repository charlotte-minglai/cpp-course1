// 问题1：如果基类不定义任何构造函数，会怎么样？
// Base 没有用户声明的构造函数，编译器会隐式生成一个默认构造函数；
// 它不会初始化 int a，所以 a 的值是不确定的。
#include <iostream>
using namespace std;

class Base {
public:
    // Base()  { a = 0; }
    // Base(int i) { a = i; }
protected:
    int a;
};

class Derived : public Base {
public:
    Derived() { b = 0; }
    Derived(int i) { b = i; }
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

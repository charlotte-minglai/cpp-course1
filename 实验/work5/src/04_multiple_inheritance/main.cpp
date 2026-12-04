// 练习4：多继承方式下构造函数和析构函数的调用顺序
// C 的声明顺序是 public B, public A，构造顺序按声明顺序 B、A、C，
// 与初始化列表里 A(k+2)、B(k-2) 的书写顺序无关。
#include <iostream>
using namespace std;

class A {
public:
    A(int i) { a = i; cout << "A Constructor" << endl; }
    void disp() { cout << "a=" << a << endl; }
    ~A() { cout << "A Destructor" << endl; }
private:
    int a;
};

class B {
public:
    B(int j) { b = j; cout << "B Constructor" << endl; }
    void disp() { cout << "b=" << b << endl; }
    ~B() { cout << "B Destructor" << endl; }
private:
    int b;
};

class C : public B, public A {      // B 在前，A 在后
public:
    C(int k) : A(k + 2), B(k - 2) { // 初始化列表的书写顺序不影响调用顺序
        c = k;
        cout << "C Constructor" << endl;
    }
    void disp() {
        A::disp();                  // 同名成员用类名限定
        B::disp();
        cout << "c=" << c << endl;
    }
    ~C() { cout << "C Destructor" << endl; }
private:
    int c;
};

int main()
{
    C obj(10);
    obj.disp();
    cin.ignore();
    return 0;
}

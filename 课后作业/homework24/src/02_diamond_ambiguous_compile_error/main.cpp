// 基础题 ②：菱形普通继承下 d.var0 为什么编译失败 —— 故意展示二义性错误
#include <iostream>

using namespace std;

class Base0 {
public:
    int var0 = 0;
    void fun0() { cout << "Member of Base0" << endl; }
};

class Base1 : public Base0 {
public:
    int var1 = 1;
};

class Base2 : public Base0 {
public:
    int var2 = 2;
};

class Derived : public Base1, public Base2 {
public:
    int var = 3;
};

int main() {
    Derived d;
    d.var0 = 2;      // 错误：Base1::var0 还是 Base2::var0？
    d.fun0();        // 错误：fun0 同样有两份

    d.var1 = 4;
    d.var2 = 5;
    d.var = 6;
    cout << d.var1 << d.var2 << d.var << endl;
    return 0;
}

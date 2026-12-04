// 纯虚析构函数演示：纯虚析构函数存在，而且必须给出函数体。
// 含纯虚析构函数的类仍是抽象类，不能定义对象。
#include <iostream>

using namespace std;

class Base {
public:
    virtual ~Base() = 0;  // 声明为纯虚，使 Base 成为抽象类
};

// 纯虚析构函数必须有定义：派生类析构时会自动调用基类析构函数
Base::~Base() { cout << "Base::~Base()（纯虚析构函数的定义被执行）" << endl; }

class Derived : public Base {
public:
    Derived() { cout << "Derived::Derived()" << endl; }
    ~Derived() override { cout << "Derived::~Derived()" << endl; }
};

int main() {
    // Base b;  // 错误：Base 是抽象类

    cout << "--- 通过基类指针 new/delete ---" << endl;
    Base *p = new Derived;
    delete p;  // 先 Derived::~Derived()，再 Base::~Base()

    cout << "--- 栈对象 ---" << endl;
    Derived d;

    return 0;
}

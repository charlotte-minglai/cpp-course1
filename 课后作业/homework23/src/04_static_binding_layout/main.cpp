// 挑战题 ⑤：为什么 ptr->display() 不调用派生版本（内存布局与静态绑定）
// Base1/Base2/Derived 都是空类（只含非虚成员函数），对象中没有 vptr。
// 调用表达式 ptr->display() 的名字查找只看 ptr 的静态类型 Base1*，
// 编译期直接生成对 Base1::display 的调用，与对象实际动态类型无关。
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
    ptr->display();       // 编译期已确定调用 Base1::display
}

int main() {
    Base1 base1;
    Base2 base2;
    Derived derived;

    cout << "sizeof(Base1)=" << sizeof(Base1)
         << ", sizeof(Base2)=" << sizeof(Base2)
         << ", sizeof(Derived)=" << sizeof(Derived) << endl;

    cout << "&derived=" << static_cast<const void *>(&derived)
         << ", Base1 subobject offset="
         << reinterpret_cast<const char *>(static_cast<Base1 *>(&derived))
            - reinterpret_cast<const char *>(&derived)
         << " (base subobject starts at offset 0)" << endl;

    fun(&base1);
    fun(&base2);
    fun(&derived);

    cout << "\nAll three calls print Base1::display(), because display() is\n"
            "non-virtual and ptr's static type is Base1*." << endl;
    return 0;
}

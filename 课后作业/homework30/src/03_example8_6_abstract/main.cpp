// 例 8-6：纯虚函数与抽象类
// Base1 的 display() 被声明为纯虚函数，Base1 成为抽象类；
// 只有实现了 display() 的 Base2、Derived 才能定义对象。
#include <iostream>

using namespace std;

class Base1 {
public:
    virtual void display() const = 0;  // 纯虚函数，Base1 是抽象类
    virtual ~Base1() {}                // 抽象类也应提供虚析构函数
};

class Base2 : public Base1 {
public:
    void display() const override { cout << "Base2::display()" << endl; }
};

class Derived : public Base2 {
public:
    void display() const override { cout << "Derived::display()" << endl; }
};

// 抽象类不能按值传参，但可以用指针/引用指向具体派生类对象
void fun(Base1 *ptr) { ptr->display(); }
void funRef(const Base1 &ref) { ref.display(); }

int main() {
    Base2 base2;
    Derived derived;

    // Base1 base1;  // 若取消注释，编译报错：不能实例化抽象类

    cout << "--- 通过抽象基类指针调用 ---" << endl;
    fun(&base2);
    fun(&derived);

    cout << "--- 通过抽象基类引用调用 ---" << endl;
    funRef(base2);
    funRef(derived);

    cout << "--- 抽象基类指针数组 ---" << endl;
    Base1 *arr[2] = {&base2, &derived};
    for (int i = 0; i < 2; ++i) {
        arr[i]->display();
    }

    return 0;
}

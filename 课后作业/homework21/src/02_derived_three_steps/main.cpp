// 基础题 ③：派生类生成过程的三步
// 1. 吸收基类成员：Derived 对象里包含完整的 Base 子对象
// 2. 改造基类成员：在 Derived 中重新定义 show()，隐藏 Base::show()
// 3. 新增派生类成员：新增数据成员 y 与成员函数 extra()
#include <iostream>

using namespace std;

class Base {
public:
    explicit Base(int x = 0) : x(x) {
        cout << "Base ctor   , x=" << x << endl;
    }
    ~Base() {
        cout << "Base dtor" << endl;
    }
    void show() const {
        cout << "Base::show   , x=" << x << endl;
    }
    int getX() const { return x; }
protected:
    int x;
};

class Derived : public Base {
public:
    Derived(int x, int y) : Base(x), y(y) {   // 构造时先构造基类子对象
        cout << "Derived ctor, y=" << y << endl;
    }
    ~Derived() {
        cout << "Derived dtor" << endl;
    }
    // 第二步“改造”：同名同参数，隐藏基类版本（不是重载，作用域不同）
    void show() const {
        cout << "Derived::show, x=" << x << ", y=" << y << endl;
    }
    // 第三步“新增”
    void extra() const {
        cout << "Derived::extra, x+y=" << x + y << endl;
    }
private:
    int y;
};

int main() {
    cout << "sizeof(Base)=" << sizeof(Base)
         << ", sizeof(Derived)=" << sizeof(Derived) << endl;

    Derived d(1, 2);
    d.show();          // 调用改造后的版本
    d.Base::show();    // 显式访问被吸收的基类版本
    d.extra();         // 派生类新增的成员函数
    cout << "getX() from Base = " << d.getX() << endl;

    cout << "--- leaving main ---" << endl;
    return 0;          // 析构顺序：Derived 先，Base 后
}

// 挑战题 ⑥：dynamic_cast 的引用形式失败时抛出 std::bad_cast，如何捕获。
#include <iostream>
#include <typeinfo>

using namespace std;

class Base {
public:
    virtual ~Base() {}
};

class Derived1 : public Base {
public:
    void hello() const { cout << "  Derived1::hello()" << endl; }
};

class Derived2 : public Base {
public:
    void hello() const { cout << "  Derived2::hello()" << endl; }
};

void tryCast(Base &ref) {
    try {
        Derived1 &d = dynamic_cast<Derived1 &>(ref);  // 失败会抛异常，不会返回空引用
        cout << "引用转换成功，对象确实是 Derived1" << endl;
        d.hello();
    } catch (const bad_cast &e) {
        cout << "引用转换失败，捕获 std::bad_cast：what() = \"" << e.what() << "\"" << endl;
    }
}

int main() {
    Derived1 d1;
    Derived2 d2;
    Base b;

    cout << "--- 绑定 Derived1 ---" << endl;
    tryCast(d1);

    cout << "--- 绑定 Derived2 ---" << endl;
    tryCast(d2);

    cout << "--- 绑定 Base ---" << endl;
    tryCast(b);

    cout << "\n对照：指针形式失败返回 nullptr，不抛异常" << endl;
    Base *p = &d2;
    Derived1 *q = dynamic_cast<Derived1 *>(p);
    cout << "dynamic_cast<Derived1*>(&d2) = " << q << "（nullptr）" << endl;

    return 0;
}

// 挑战题 ⑥：dynamic_cast 如何安全地做反向转换（基类指针/引用 -> 派生类）
// 前提：基类必须是多态类型（至少有一个虚函数），运行时才有 RTTI 信息。
#include <iostream>
#include <typeinfo>

using namespace std;

class Base {
public:
    virtual ~Base() = default;
    virtual void who() const { cout << "Base" << endl; }
};

class Derived : public Base {
public:
    void who() const override { cout << "Derived" << endl; }
    void onlyDerived() const { cout << "Derived-specific operation" << endl; }
};

class Other : public Base {
public:
    void who() const override { cout << "Other" << endl; }
};

void tryDowncast(Base *p) {
    cout << "dynamic type: " << typeid(*p).name() << endl;

    // 指针形式：失败返回 nullptr
    Derived *d = dynamic_cast<Derived *>(p);
    if (d != nullptr) {
        cout << "  pointer cast succeeded: ";
        d->onlyDerived();
    } else {
        cout << "  pointer cast failed, returned nullptr" << endl;
    }

    // 引用形式：失败抛出 std::bad_cast
    try {
        Derived &r = dynamic_cast<Derived &>(*p);
        cout << "  reference cast succeeded: ";
        r.onlyDerived();
    } catch (const bad_cast &e) {
        cout << "  reference cast threw bad_cast: " << e.what() << endl;
    }
}

int main() {
    Derived d;
    Other o;
    Base *p1 = &d;
    Base *p2 = &o;

    cout << "=== p1 points to a real Derived ===" << endl;
    tryDowncast(p1);

    cout << "\n=== p2 points to an Other ===" << endl;
    tryDowncast(p2);

    // 对比：static_cast 只做编译期地址调整，不检查动态类型
    Derived *unsafe = static_cast<Derived *>(p2);
    cout << "\nstatic_cast<Derived*>(p2) returned "
         << (unsafe != nullptr ? "non-null" : "null")
         << ", but *p2 is not a Derived; dereferencing it is undefined behavior."
         << endl;

    // 安全的做法：先 dynamic_cast 检查，再使用
    if (Derived *ok = dynamic_cast<Derived *>(p2)) {
        ok->onlyDerived();
    } else {
        cout << "checked downcast refused to treat Other as Derived." << endl;
    }
    return 0;
}

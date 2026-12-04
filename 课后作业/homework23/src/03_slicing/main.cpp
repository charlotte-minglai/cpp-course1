// 进阶题 ④：Base b = d; 的切片过程
// 只把 d 中的 Base 子对象复制到 b，Derived 新增的成员被丢弃。
#include <iostream>

using namespace std;

class Base {
public:
    explicit Base(int i = 1) : id(i) {}
    void show() const { cout << "Base::show, id=" << id << endl; }
    int id;
};

class Derived : public Base {
public:
    Derived(int i, int e) : Base(i), extra(e) {}
    void showDerived() const {
        cout << "Derived::showDerived, id=" << id << ", extra=" << extra << endl;
    }
    int extra;
};

int main() {
    Derived d(7, 99);
    Base b = d;                 // 切片：调用 Base 的拷贝构造，只复制 id

    cout << "sizeof(Base)=" << sizeof(Base)
         << ", sizeof(Derived)=" << sizeof(Derived) << endl;
    cout << "&d=" << static_cast<const void *>(&d)
         << ", Base subobject of d=" << static_cast<const void *>(static_cast<Base *>(&d))
         << ", offset=" << reinterpret_cast<const char *>(static_cast<Base *>(&d))
                          - reinterpret_cast<const char *>(&d) << endl;
    cout << "&b=" << static_cast<const void *>(&b)
         << " (a separate complete Base object)" << endl;

    cout << "\nbefore: b.id=" << b.id << ", d.id=" << d.id << ", d.extra=" << d.extra << endl;

    b.id = 1000;                // 修改副本，不影响原对象
    cout << "after b.id=1000: b.id=" << b.id << ", d.id=" << d.id << endl;

    Base &ref = d;              // 引用不切片
    ref.id = 55;
    cout << "after ref.id=55: d.id=" << d.id << ", d.extra=" << d.extra << endl;

    b.show();
    d.showDerived();            // 原对象仍然完整
    return 0;
}

// 基础题 ①：三种继承方式下基类成员属性的变化
// 用 static_assert 在编译期验证：只有公有继承的派生类指针能隐式转成基类指针。
#include <iostream>
#include <type_traits>

using namespace std;

class Base {
public:
    int pub = 1;
    void showPub() const { cout << "Base::showPub, pub=" << pub << endl; }
protected:
    int prot = 2;
private:
    int priv = 3;          // 无论哪种继承方式，派生类都不能直接访问
};

class PubDerived : public Base {      // public 继承
public:
    void inside() const {
        cout << "[public   ] inside : pub=" << pub
             << ", prot=" << prot << endl;   // public/protected 均可访问
    }
    Base *toBase() { return this; }          // 内部可向上转换
};

class ProtDerived : protected Base {  // protected 继承
public:
    void inside() const {
        cout << "[protected] inside : pub=" << pub
             << ", prot=" << prot << endl;   // 二者在派生类中变为 protected
    }
    Base *toBase() { return this; }
};

class PrivDerived : private Base {    // private 继承
public:
    void inside() const {
        cout << "[private  ] inside : pub=" << pub
             << ", prot=" << prot << endl;   // 二者在派生类中变为 private
    }
    Base *toBase() { return this; }
};

// 编译期检查：派生类指针 -> 基类指针 是否可访问
static_assert(is_convertible<PubDerived *, Base *>::value,
              "public inheritance allows upcast");
static_assert(!is_convertible<ProtDerived *, Base *>::value,
              "protected inheritance forbids outside upcast");
static_assert(!is_convertible<PrivDerived *, Base *>::value,
              "private inheritance forbids outside upcast");

int main() {
    cout << "=== inside derived classes ===" << endl;
    PubDerived a;
    ProtDerived b;
    PrivDerived c;
    a.inside();
    b.inside();
    c.inside();

    cout << "\n=== outside: only public inheritance keeps public members public ===" << endl;
    cout << "a.pub = " << a.pub << endl;       // OK
    a.showPub();                                // OK
    // cout << b.pub;                           // 错误：protected 继承后 pub 为 protected
    // cout << c.pub;                           // 错误：private 继承后 pub 为 private

    cout << "\n=== upcast ===" << endl;
    Base *pa = &a;               // OK
    cout << "Base* pa = &a; pa->pub = " << pa->pub << endl;
    // Base *pb = &b;            // 错误：protected 继承，类外不能转换
    // Base *pc = &c;            // 错误：private 继承，类外不能转换
    Base *pb = b.toBase();       // 在派生类内部完成转换是允许的
    Base *pc = c.toBase();
    cout << "inside-class conversion: pb->pub=" << pb->pub
         << ", pc->pub=" << pc->pub << endl;

    cout << "\n=== sizeof ===" << endl;
    cout << "sizeof(Base)=" << sizeof(Base)
         << ", sizeof(PubDerived)=" << sizeof(PubDerived)
         << ", sizeof(ProtDerived)=" << sizeof(ProtDerived)
         << ", sizeof(PrivDerived)=" << sizeof(PrivDerived) << endl;

    cout << "\nstatic_assert results: public upcast OK, "
            "protected/private upcast rejected." << endl;
    return 0;
}

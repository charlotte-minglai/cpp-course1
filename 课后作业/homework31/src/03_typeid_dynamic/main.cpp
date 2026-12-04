// 例 8-9（typeid 获取动态类型）与例 8-10（dynamic_cast 安全向下转型）
//
// 注意：GCC 的 typeid(...).name() 返回的是经过名称修饰（mangling）的字符串，
// 例如 7Derived1，而不是可读的 "Derived1"。本程序同时打印原始修饰名，并用
// GCC 扩展 abi::__cxa_demangle 解码后对照；MSVC 下 name() 通常直接可读。
#include <cstdlib>
#include <iostream>
#include <string>
#include <typeinfo>

#if defined(__GNUG__)
#include <cxxabi.h>
#endif

using namespace std;

class Base {
public:
    virtual ~Base() {}
    virtual const char *tag() const { return "Base"; }
};

class Derived1 : public Base {
public:
    void f() const { cout << "  调用 Derived1 特有的 f()" << endl; }
    const char *tag() const override { return "Derived1"; }
};

class Derived2 : public Base {
public:
    void g() const { cout << "  调用 Derived2 特有的 g()" << endl; }
    const char *tag() const override { return "Derived2"; }
};

// 把 GCC 的修饰名解码成可读名字；其他编译器原样返回
string demangle(const char *name) {
#if defined(__GNUG__)
    int status = 0;
    char *p = abi::__cxa_demangle(name, nullptr, nullptr, &status);
    string result = (status == 0 && p != nullptr) ? p : name;
    free(p);
    return result;
#else
    return name;
#endif
}

void showType(const char *label, Base *p) {
    cout << label << ":\n";
    cout << "  typeid(*p).name() = " << typeid(*p).name()
         << "  （解码后：" << demangle(typeid(*p).name()) << "）\n";
    cout << "  typeid(p).name()  = " << typeid(p).name()
         << "  （解码后：" << demangle(typeid(p).name()) << "）\n";
}

// 例 8-10：用 dynamic_cast 判断能否安全向下转型
void process(Base *p) {
    if (Derived1 *d1 = dynamic_cast<Derived1 *>(p)) {
        cout << "dynamic_cast<Derived1*> 成功" << endl;
        d1->f();
    } else if (Derived2 *d2 = dynamic_cast<Derived2 *>(p)) {
        cout << "dynamic_cast<Derived2*> 成功" << endl;
        d2->g();
    } else {
        cout << "dynamic_cast 失败，返回 nullptr（对象不是 Derived1/Derived2）" << endl;
    }
}

// 非多态类型：没有虚函数，typeid 只能给出静态类型
class NBase {
public:
    void hello() const {}
};
class NDerived : public NBase {};

int main() {
    Base b;
    Derived1 d1;
    Derived2 d2;

    cout << "=== 例 8-9：typeid 与动态类型 ===" << endl;
    showType("Base 对象", &b);
    showType("Derived1 对象（用 Base* 指向）", &d1);
    showType("Derived2 对象（用 Base* 指向）", &d2);

    cout << "\n类型比较：" << endl;
    Base *p = &d1;
    cout << boolalpha;
    cout << "  typeid(*p) == typeid(Derived1) ? " << (typeid(*p) == typeid(Derived1)) << endl;
    cout << "  typeid(*p) == typeid(Derived2) ? " << (typeid(*p) == typeid(Derived2)) << endl;
    cout << "  typeid(*p) == typeid(Base)     ? " << (typeid(*p) == typeid(Base)) << endl;

    cout << "\n=== 例 8-10：dynamic_cast 指针形式 ===" << endl;
    process(&d1);
    process(&d2);
    process(&b);

    cout << "\n=== 向上转型与 void* 转换 ===" << endl;
    Derived1 *pd = &d1;
    Base *up = dynamic_cast<Base *>(pd);  // 向上转型总是成功
    cout << "向上转型后 tag() = " << up->tag() << endl;
    void *mostDerived = dynamic_cast<void *>(up);  // 指向最派生的完整对象
    cout << "dynamic_cast<void*>(up) 与 &d1 相同？" << (mostDerived == static_cast<void *>(&d1)) << endl;

    cout << "\n=== 对照：非多态类型没有动态类型信息 ===" << endl;
    NDerived nd;
    NBase *np = &nd;  // 静态类型 NBase*，实际指向 NDerived
    cout << "  typeid(*np).name() = " << typeid(*np).name()
         << "（解码后：" << demangle(typeid(*np).name()) << "）" << endl;
    cout << "  typeid(nd).name()  = " << typeid(nd).name()
         << "（解码后：" << demangle(typeid(nd).name()) << "）" << endl;
    cout << "  说明：NBase 没有虚函数，typeid(*np) 不求值，只按静态类型 NBase 给出结果。" << endl;

    return 0;
}

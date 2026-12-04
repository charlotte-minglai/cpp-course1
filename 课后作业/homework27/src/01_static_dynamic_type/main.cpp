#include <cxxabi.h>

#include <cstdlib>
#include <iostream>
#include <string>
#include <typeinfo>

// 演示静态类型与动态类型。dynamicName 只用于把 typeid 的修饰名还原成可读名字，
// 真实工程中通常不需要依赖 ABI 的 demangle 接口。
std::string demangle(const char* name) {
    int status = 0;
    char* p = abi::__cxa_demangle(name, nullptr, nullptr, &status);
    std::string result = (status == 0 && p != nullptr) ? p : name;
    std::free(p);
    return result;
}

struct Base {
    virtual ~Base() = default;
    virtual void f() const { std::cout << "Base::f\n"; }
};

struct Derived : Base {
    void f() const override { std::cout << "Derived::f\n"; }
};

struct Further : Derived {
    void f() const override { std::cout << "Further::f\n"; }
};

template <typename T>
void report(const char* label, T* p, const char* staticType) {
    std::cout << "[" << label << "] 静态类型 " << staticType << "，动态类型 "
              << demangle(typeid(*p).name()) << '\n';
    std::cout << "    typeid(p).name()  = " << demangle(typeid(p).name())
              << "（指针本身的静态类型）\n";
    std::cout << "    typeid(*p).name() = " << demangle(typeid(*p).name())
              << "（p 所指对象的动态类型）\n";
    std::cout << "    p->f() -> ";
    p->f();
}

int main() {
    Base b;
    Derived d;
    Further f;

    Base* p1 = &b;
    Base* p2 = &d;
    Base* p3 = &f;
    Derived* p4 = &f;   // 派生类指针指向更派生的对象
    Base* p5 = p4;      // 隐式向上转换，静态类型变为 Base*

    std::cout << "==== 五个指针的静态类型与动态类型 ====\n";
    report("p1", p1, "Base*");
    report("p2", p2, "Base*");
    report("p3", p3, "Base*");
    report("p4", p4, "Derived*");
    report("p5", p5, "Base*");

    std::cout << "\n==== 引用与对象切片 ====\n";
    Base& r = f;
    std::cout << "Base& r = f; typeid(r).name() = " << demangle(typeid(r).name())
              << "，r.f() -> ";
    r.f();

    Base sliced = f;  // 对象切片：只复制 Base 子对象
    std::cout << "Base sliced = f; typeid(sliced).name() = "
              << demangle(typeid(sliced).name()) << "，sliced.f() -> ";
    sliced.f();

    std::cout << "\n==== 值传递、引用传递、指针传递 ====\n";
    auto callByValue = [](Base x) { x.f(); };
    auto callByRef = [](Base& x) { x.f(); };
    auto callByPtr = [](Base* x) { x->f(); };
    std::cout << "按值传递 f：   "; callByValue(f);
    std::cout << "按引用传递 f： "; callByRef(f);
    std::cout << "按指针传递 f： "; callByPtr(&f);
    return 0;
}

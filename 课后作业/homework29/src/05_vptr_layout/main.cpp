// 例 8-4 三个对象的 vptr -> vtable 布局探针（GCC / Itanium C++ ABI）
//
// 说明：C++ 标准不规定 vptr/vtable 的具体布局，下面是 GCC(MinGW-w64) 的
// 实际实现：对象起始处存放 vptr；vptr 指向 vtable 的“第一个虚函数槽”，
// 因此 vptr[-2] 是 offset-to-top，vptr[-1] 是 type_info 指针，vptr[0] 是
// 第一个虚函数（display）的地址。仅用于学习，不可移植。
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <typeinfo>

using namespace std;

class Base1 {
public:
    virtual void display() const { cout << "Base1::display()" << endl; }
};

class Base2 : public Base1 {
public:
    void display() const override { cout << "Base2::display()" << endl; }
};

class Derived : public Base2 {
public:
    void display() const override { cout << "Derived::display()" << endl; }
};

// 无 virtual 的对照层次：对象里没有 vptr
namespace plain {
class Base1 {
public:
    void display() const { cout << "plain::Base1::display()" << endl; }
};
class Base2 : public Base1 {
public:
    void display() const { cout << "plain::Base2::display()" << endl; }
};
class Derived : public Base2 {
public:
    void display() const { cout << "plain::Derived::display()" << endl; }
};
}  // namespace plain

// 取出对象起始处的指针值，即 vptr
template <typename T>
const uintptr_t *vptr_of(const T &obj) {
    static_assert(sizeof(uintptr_t) == sizeof(void *), "需要 64 位指针环境");
    uintptr_t raw = 0;
    memcpy(&raw, &obj, sizeof(raw));  // 避免严格别名问题
    return reinterpret_cast<const uintptr_t *>(raw);
}

void dump(const char *label, const void *obj, size_t size, const uintptr_t *vt) {
    cout << label << ":\n";
    cout << "  sizeof = " << size << "，对象地址 = " << obj
         << "，vptr = " << static_cast<const void *>(vt) << "\n";
    if (vt == nullptr) {
        cout << "  (没有 vptr)" << endl;
        return;
    }
    const type_info *ti = reinterpret_cast<const type_info *>(vt[-1]);
    cout << "  vtable 地址       = " << static_cast<const void *>(vt) << "\n";
    cout << "  vt[-2] 偏移量     = " << static_cast<long long>(vt[-2]) << "\n";
    cout << "  vt[-1] type_info  = " << static_cast<const void *>(ti)
         << "，name() = " << ti->name() << "\n";
    cout << "  vt[0]  display()  = " << reinterpret_cast<const void *>(vt[0]) << "\n";
}

int main() {
    Base1 base1;
    Base2 base2;
    Derived derived;

    cout << "=== 例 8-4 三个多态对象 ===" << endl;
    dump("Base1 base1", &base1, sizeof(base1), vptr_of(base1));
    dump("Base2 base2", &base2, sizeof(base2), vptr_of(base2));
    dump("Derived derived", &derived, sizeof(derived), vptr_of(derived));

    cout << "\n=== 无 virtual 的对照（例 8-4 去掉 virtual 的类）===" << endl;
    plain::Base1 pbase1;
    plain::Base2 pbase2;
    plain::Derived pderived;
    cout << "plain::Base1   sizeof = " << sizeof(pbase1) << "（空类占 1 字节，无 vptr）" << endl;
    cout << "plain::Base2   sizeof = " << sizeof(pbase2) << endl;
    cout << "plain::Derived sizeof = " << sizeof(pderived) << endl;
    cout << "对照：多态对象至少多出一个指针大小的 vptr，所以 sizeof 为 8。" << endl;

    cout << "\n结论：三个多态对象的 vptr 各不相同，分别指向 Base1/Base2/Derived "
         << "三张 vtable；同一张表的 vt[0] 指向各自版本的 display()。" << endl;
    return 0;
}

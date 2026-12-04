// 挑战题 ⑥：vbptr / 虚基类表指针的内存布局（查资料 + 本机验证）
// MSVC 用 vbptr 指向虚基类表；GCC/Clang 使用 Itanium ABI：
// 虚基类子对象放在对象末尾，偏移量记录在 vtable/vtt 中。
#include <cstring>
#include <iostream>

using namespace std;

class Plain {              // 普通类，无虚基类
public:
    int x = 1;
};

class VBase {              // 将被虚继承的基类（本身非多态）
public:
    int vb = 2;
};

class VDerived : virtual public VBase {   // 含虚基类，但没有虚函数
public:
    int y = 3;
};

class PBase {              // 多态基类
public:
    virtual ~PBase() {}
    int x = 4;
};

class PDerived : virtual public PBase {   // 多态 + 虚基类
public:
    int y = 5;
};

template <typename T>
long offsetOf(const void *obj, const T *member) {
    return static_cast<long>(reinterpret_cast<const char *>(member)
                             - reinterpret_cast<const char *>(obj));
}

int main() {
    cout << "sizeof(Plain)=" << sizeof(Plain)
         << ", sizeof(VBase)=" << sizeof(VBase)
         << ", sizeof(VDerived)=" << sizeof(VDerived) << endl;
    cout << "sizeof(PBase)=" << sizeof(PBase)
         << ", sizeof(PDerived)=" << sizeof(PDerived) << endl;

    VDerived vd;
    cout << "\nVDerived (virtual base, no virtual function):" << endl;
    cout << "  &vd=" << static_cast<const void *>(&vd)
         << ", &vd.y offset=" << offsetOf(&vd, &vd.y)
         << ", &vd.vb offset=" << offsetOf(&vd, &vd.vb) << endl;

    // 如果对象开头保存了一个指针（GCC 的 vptr），它应指向只读数据段。
    void *firstWord = nullptr;
    memcpy(&firstWord, reinterpret_cast<const unsigned char *>(&vd),
           sizeof(firstWord));
    cout << "  first 8 bytes as pointer = " << firstWord << endl;

    PDerived pd;
    cout << "\nPDerived (polymorphic, virtual base):" << endl;
    cout << "  &pd=" << static_cast<const void *>(&pd)
         << ", &pd.y offset=" << offsetOf(&pd, &pd.y)
         << ", &pd.x offset=" << offsetOf(&pd, &pd.x) << endl;
    void *firstWord2 = nullptr;
    memcpy(&firstWord2, reinterpret_cast<const unsigned char *>(&pd),
           sizeof(firstWord2));
    cout << "  first 8 bytes as pointer = " << firstWord2 << endl;

    cout << "\nGCC on x86-64 follows the Itanium ABI: virtual base subobjects\n"
            "are placed at the end of the most-derived object; offsets are\n"
            "stored in the vtable, so there is no separate MSVC-style vbptr."
         << endl;
    return 0;
}

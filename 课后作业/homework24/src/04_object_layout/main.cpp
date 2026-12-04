// 进阶题 ④：普通菱形继承与虚基类继承的对象存储结构对比
// 用成员地址偏移验证：普通继承有两份 var0；虚继承只有一份，且放在对象末尾。
#include <iostream>

using namespace std;

// ---------- 普通菱形继承 ----------
class NBase0 {
public:
    int var0 = 0;
};
class NBase1 : public NBase0 {
public:
    int var1 = 1;
};
class NBase2 : public NBase0 {
public:
    int var2 = 2;
};
class NDerived : public NBase1, public NBase2 {
public:
    int var = 3;
};

// ---------- 虚基类菱形继承 ----------
class VBase0 {
public:
    int var0 = 0;
};
class VBase1 : virtual public VBase0 {
public:
    int var1 = 1;
};
class VBase2 : virtual public VBase0 {
public:
    int var2 = 2;
};
class VDerived : public VBase1, public VBase2 {
public:
    int var = 3;
};

template <typename T>
long offsetOf(const void *obj, const T *member) {
    return static_cast<long>(reinterpret_cast<const char *>(member)
                             - reinterpret_cast<const char *>(obj));
}

int main() {
    cout << "=== ordinary diamond ===" << endl;
    NDerived nd;
    cout << "sizeof(NDerived)=" << sizeof(NDerived)
         << " (NBase0=" << sizeof(NBase0) << ", NBase1=" << sizeof(NBase1)
         << ", NBase2=" << sizeof(NBase2) << ")" << endl;
    cout << "NBase1 subobject offset = "
         << offsetOf(&nd, static_cast<NBase1 *>(&nd)) << endl;
    cout << "NBase2 subobject offset = "
         << offsetOf(&nd, static_cast<NBase2 *>(&nd)) << endl;
    cout << "NBase1::var0 offset = " << offsetOf(&nd, &nd.NBase1::var0) << endl;
    cout << "NBase2::var0 offset = " << offsetOf(&nd, &nd.NBase2::var0) << endl;
    cout << "var1 offset = " << offsetOf(&nd, &nd.var1)
         << ", var2 offset = " << offsetOf(&nd, &nd.var2)
         << ", var offset = " << offsetOf(&nd, &nd.var) << endl;
    cout << "two var0 copies? "
         << (&nd.NBase1::var0 != &nd.NBase2::var0 ? "yes" : "no") << endl;

    cout << "\n=== virtual-base diamond ===" << endl;
    VDerived vd;
    cout << "sizeof(VDerived)=" << sizeof(VDerived)
         << " (VBase0=" << sizeof(VBase0) << ", VBase1=" << sizeof(VBase1)
         << ", VBase2=" << sizeof(VBase2) << ")" << endl;
    cout << "VBase1 subobject offset = "
         << offsetOf(&vd, static_cast<VBase1 *>(&vd)) << endl;
    cout << "VBase2 subobject offset = "
         << offsetOf(&vd, static_cast<VBase2 *>(&vd)) << endl;
    cout << "var1 offset = " << offsetOf(&vd, &vd.var1)
         << ", var2 offset = " << offsetOf(&vd, &vd.var2)
         << ", var offset = " << offsetOf(&vd, &vd.var) << endl;
    cout << "shared var0 offset = " << offsetOf(&vd, &vd.var0) << endl;
    VBase0 &via1 = static_cast<VBase1 &>(vd);
    VBase0 &via2 = static_cast<VBase2 &>(vd);
    cout << "var0 reached via Base1 and Base2 is the same object? "
         << (&via1.var0 == &via2.var0 ? "yes" : "no") << endl;

    cout << "\nObjects use the Itanium C++ ABI layout produced by GCC on x86-64."
         << endl;
    return 0;
}

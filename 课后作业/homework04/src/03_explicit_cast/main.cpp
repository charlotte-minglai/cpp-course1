// L2 显式类型转换：static_cast / dynamic_cast / const_cast / reinterpret_cast
#include <cstdint>
#include <iostream>

struct Base {
    virtual ~Base() = default;
};

struct Derived : Base {
    int value = 42;
};

struct Other : Base {
    int value = 7;
};

int main() {
    int value = 10;

    // 1. static_cast：相关类型之间的转换，编译期检查
    const double half = static_cast<double>(7) / 2;
    const int truncated = static_cast<int>(3.9);
    void* vp = &value;
    int* ip = static_cast<int*>(vp);
    std::cout << "static_cast: 7/2 = " << half
              << ", (int)3.9 = " << truncated
              << ", void* -> int* = " << *ip << '\n';

    // 2. dynamic_cast：多态类型的运行时检查
    Derived derived;
    Base* base = &derived;
    Derived* dp = dynamic_cast<Derived*>(base);
    Other* op = dynamic_cast<Other*>(base);
    std::cout << "dynamic_cast: Derived* "
              << (dp != nullptr ? "ok" : "nullptr");
    if (dp != nullptr) {
        std::cout << " (value = " << dp->value << ")";
    }
    std::cout << ", Other* " << (op != nullptr ? "ok" : "nullptr") << '\n';

    // 3. const_cast：去掉 const；底层对象必须本来就不是 const
    const int& cref = value;
    const_cast<int&>(cref) = 20;
    std::cout << "const_cast: value = " << value << '\n';

    // 4. reinterpret_cast：重新解释比特位，最危险
    const std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(&value);
    int* rp = reinterpret_cast<int*>(addr);
    std::cout << "reinterpret_cast: address round-trip -> " << *rp << '\n';
    return 0;
}

// 三种参数传递方式：值、引用、指针
#include <iostream>

void byValue(int x) {
    std::cout << "  值传递：函数内 x 的地址 = " << static_cast<const void*>(&x) << "\n";
    x += 100;
    std::cout << "  值传递：函数内修改后 x = " << x << "\n";
}

void byReference(int& x) {
    std::cout << "  引用传递：函数内 x 的地址 = " << static_cast<const void*>(&x) << "\n";
    x += 100;
    std::cout << "  引用传递：函数内修改后 x = " << x << "\n";
}

void byPointer(int* x) {
    std::cout << "  指针传递：形参保存的地址 = " << static_cast<const void*>(x) << "\n";
    if (x != nullptr) {
        *x += 100;
        std::cout << "  指针传递：函数内修改后 *x = " << *x << "\n";
    }
}

void byConstReference(const int& x) {
    std::cout << "  const 引用：只读，x = " << x
              << "，地址 = " << static_cast<const void*>(&x) << "\n";
}

int main() {
    int a = 1;
    std::cout << "初始 a = " << a << "，a 的地址 = "
              << static_cast<const void*>(&a) << "\n";
    byValue(a);
    std::cout << "值传递调用后 a = " << a << "\n\n";

    byReference(a);
    std::cout << "引用传递调用后 a = " << a << "\n\n";

    byPointer(&a);
    std::cout << "指针传递调用后 a = " << a << "\n\n";

    byConstReference(a);

    std::cout << "结论：值传递复制实参，函数内地址不同；引用和指针都操作原对象，"
                 "引用语法更安全（不能为空、不能重新绑定），指针更灵活（可为空、可改指向）。\n";
    return 0;
}

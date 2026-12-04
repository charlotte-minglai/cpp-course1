// 本文件故意演示“函数模板偏特化”的编译错误，不参与正常编译。
// 标准 C++ 只允许类模板偏特化，函数模板只能全特化，不能偏特化。
#include <iostream>

template <class T>
void show(T value) {
    std::cout << "通用版本: " << value << '\n';
}

// 下面这行是“函数模板偏特化”的写法，标准不允许，编译报错。
template <class T>
void show<T*>(T* value) {
    std::cout << "指针版本: " << *value << '\n';
}

int main() {
    int x = 7;
    show(3);
    show(&x);
    return 0;
}

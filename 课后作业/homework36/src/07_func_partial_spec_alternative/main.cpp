#include <iostream>
#include <string>

// ---------- 1. 类模板允许偏特化：Printer<T*> 是合法的偏特化 ----------
template <class T>
struct Printer {
    static void print(const T& value) {
        std::cout << "Printer<T> 通用版本: " << value << '\n';
    }
};

template <class T>
struct Printer<T*> { // 类模板偏特化：只对指针类型生效
    static void print(T* value) {
        std::cout << "Printer<T*> 偏特化: " << *value << '\n';
    }
};

// ---------- 2. 函数模板不能偏特化，但可以重载 ----------
template <class T>
void show(T value) {
    std::cout << "show 通用模板: " << value << '\n';
}

template <class T>
void show(T* value) { // 普通重载，不是偏特化
    std::cout << "show 指针重载: " << *value << '\n';
}

// ---------- 3. 函数模板可以全特化（不是偏特化） ----------
template <>
void show<int>(int value) {
    std::cout << "show<int> 全特化: " << value << '\n';
}

int main() {
    std::cout << "挑战题 6 的可编译替代方案\n\n";

    std::cout << "类模板偏特化：\n";
    Printer<int> intPrinter;
    intPrinter.print(42);
    int x = 7;
    Printer<int*> pointerPrinter;
    pointerPrinter.print(&x); // 自动选中 Printer<T*> 偏特化
    Printer<std::string> stringPrinter;
    stringPrinter.print("text");

    std::cout << "\n函数模板：重载 + 全特化：\n";
    show(3);           // 全特化 show<int>
    show(3.5);         // 通用模板
    show(std::string("abc")); // 通用模板
    show(&x);          // 指针重载（比通用模板更特化，重载决议优先）
    double d = 2.5;
    show(&d);          // 指针重载，T = double

    std::cout << "\n说明：Printer<T*> 是合法的类模板偏特化；\n"
                 "函数模板 show 没有偏特化，show(T*) 只是与 show(T) 并列的重载，\n"
                 "show<int> 则是允许的函数模板全特化。\n";
    return 0;
}

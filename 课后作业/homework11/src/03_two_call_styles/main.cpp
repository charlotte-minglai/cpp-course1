// 静态成员函数的两种调用方式：类名::函数() 与 对象.函数()
#include <iostream>

class Counter {
private:
    static int count;
public:
    static void increment() { ++count; }
    static int get() { return count; }
};

int Counter::count = 0;

int main() {
    // 方式一：类名 + 作用域运算符，不需要任何对象
    Counter::increment();
    Counter::increment();
    std::cout << "类名调用后：Counter::get() = " << Counter::get() << "\n";

    // 方式二：通过对象调用（对象本身不参与，静态函数没有 this）
    Counter c;
    c.increment();
    Counter* p = &c;
    p->increment();
    std::cout << "对象调用后：c.get() = " << c.get()
              << "，p->get() = " << p->get() << "\n";

    // 也可以取静态成员函数的地址，像普通函数一样调用
    int (*fn)() = &Counter::get;
    std::cout << "通过函数指针调用：fn() = " << fn() << "\n";

    std::cout << "两种写法效果完全相同；推荐用类名调用，语义更清楚，"
                 "也不会让人误以为函数使用了某个对象的状态。\n";
    return 0;
}

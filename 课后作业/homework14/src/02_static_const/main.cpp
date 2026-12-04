// 对比静态常数据成员与非静态常数据成员的初始化方式和存储差异。
#include <iostream>

class Widget {
public:
    static const int MAX_SIZE = 100;     // 整型 static const：可类内给初值
    static const double RATE;            // 非整型 static const：必须类外定义

    explicit Widget(int v) : value(v), limit(MAX_SIZE + v) {}  // 非静态常成员

    int getValue() const { return value; }
    int getLimit() const { return limit; }
    const int* valueAddress() const { return &value; }
    const int* limitAddress() const { return &limit; }
    static int maxSize() { return MAX_SIZE; }

private:
    int value;
    const int limit;                     // 每个对象独立，构造时初始化
};

// 静态常数据成员的类外定义（不带 static，需写类名限定）
const double Widget::RATE = 0.15;
// 若对 MAX_SIZE 取地址（ODR-use），也需要一份类外定义
const int Widget::MAX_SIZE;

int main() {
    Widget w1(1);
    Widget w2(5);

    std::cout << "静态常成员 Widget::MAX_SIZE = " << Widget::MAX_SIZE << '\n';
    std::cout << "静态常成员 Widget::RATE = " << Widget::RATE << '\n';
    std::cout << "静态常成员地址 &MAX_SIZE = " << &Widget::MAX_SIZE << '\n';

    std::cout << "w1.limit = " << w1.getLimit()
              << "，w2.limit = " << w2.getLimit() << '\n';
    std::cout << "w1.limit 地址 = " << w1.limitAddress()
              << "，w2.limit 地址 = " << w2.limitAddress() << '\n';
    std::cout << "w1.value 地址 = " << w1.valueAddress()
              << "，w2.value 地址 = " << w2.valueAddress() << '\n';
    std::cout << "sizeof(Widget) = " << sizeof(Widget) << " 字节\n";
    std::cout << "maxSize() = " << Widget::maxSize() << '\n';
    return 0;
}

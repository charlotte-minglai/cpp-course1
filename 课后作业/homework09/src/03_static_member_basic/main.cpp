// 静态数据成员：类内声明、类外定义并初始化，所有对象共享一份
#include <iostream>

class Widget {
private:
    static int count;      // ① 声明：只写类型和名字，不加初始值
    int id;
public:
    Widget() : id(++count) {}
    int getId() const { return id; }
    static int getCount() { return count; }   // 静态成员函数
    static const int* address() { return &count; }  // 暴露地址用于验证共享
};

// ② 定义并初始化：类外写一次，前面不能加 static
int Widget::count = 0;

int main() {
    std::cout << "创建对象前 count = " << Widget::getCount() << "\n";

    Widget a, b, c;
    std::cout << "a.id = " << a.getId() << "，b.id = " << b.getId()
              << "，c.id = " << c.getId() << "\n";
    std::cout << "三个对象看到同一份 count = " << Widget::getCount() << "\n";

    // 静态数据成员不属于某个对象，所有访问得到同一个地址
    std::cout << "count 的地址 = " << static_cast<const void*>(Widget::address()) << "\n";
    std::cout << "所有对象共享同一份 count 吗？"
              << (a.address() == b.address() && b.address() == c.address() ? "是" : "否")
              << "\n";

    // C++17 起也可在类内写 inline static int count = 0; 无需类外定义。
    return 0;
}

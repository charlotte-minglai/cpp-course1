// 本程序故意演示“实例化抽象类”的编译错误，不参与统一编译。
// Base1 含纯虚函数 display()，是抽象类，不能定义对象。
#include <iostream>

class Base1 {
public:
    virtual void display() const = 0;
    virtual ~Base1() {}
};

int main() {
    Base1 base1;  // 错误：cannot declare variable 'base1' to be of abstract type 'Base1'
    base1.display();
    return 0;
}

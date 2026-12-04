// 演示 C++ 的五种作用域：函数原型、块（局部）、类、命名空间、文件
#include <iostream>

int fileScope = 100;                 // 文件作用域（全局命名空间作用域）

namespace luojia {                   // 命名空间作用域
int nsValue = 200;
}

class ScopeDemo {                     // 类作用域：成员名在类内可见
public:
    static int classValue;            // 静态数据成员，属于类作用域
    int member;

    explicit ScopeDemo(int m) : member(m) {}

    void show() const {
        int member = 1;               // 块作用域：局部变量遮蔽同名成员
        std::cout << "块内局部 member = " << member
                  << "，类成员 this->member = " << this->member << "\n";
    }
};

int ScopeDemo::classValue = 300;

int add(int x, int y);                // 函数原型作用域：x、y 只在这条声明内可见
int add(int a, int b) { return a + b; }  // 形参名可与原型不同，互不影响

int main() {
    std::cout << "文件作用域 fileScope = " << fileScope << "\n";
    std::cout << "命名空间作用域 luojia::nsValue = " << luojia::nsValue << "\n";
    std::cout << "类作用域 ScopeDemo::classValue = " << ScopeDemo::classValue << "\n";

    ScopeDemo obj(9);
    obj.show();

    {
        int fileScope = 5;            // 块作用域：遮蔽外层同名变量
        std::cout << "块内 fileScope = " << fileScope << "（遮蔽全局）\n";
    }
    std::cout << "块外 fileScope = " << fileScope << "（全局重新可见）\n";
    std::cout << "add(2, 3) = " << add(2, 3) << "\n";
    return 0;
}

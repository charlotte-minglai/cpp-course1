// 基础题 ②：通过对象直接访问 protected 成员 —— 故意展示编译错误
#include <iostream>

class A {
protected:
    int x = 5;
};

int main() {
    A a;
    a.x = 10;                          // 错误：类外不能访问 protected 成员
    std::cout << a.x << std::endl;     // 错误：同样不能读取
    return 0;
}

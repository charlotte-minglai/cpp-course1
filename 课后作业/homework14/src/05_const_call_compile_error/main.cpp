// 本目录故意展示编译错误：常对象不能调用非 const 成员函数。
#include <iostream>

class Counter {
public:
    void inc() { ++n; }                 // 非 const 成员函数
    int get() const { return n; }       // const 成员函数
private:
    int n = 0;
};

int main() {
    const Counter c;                    // 常对象
    c.inc();                            // 错误：会修改成员，常对象不允许
    std::cout << c.get() << '\n';
    return 0;
}

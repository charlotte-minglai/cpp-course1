// 演示常对象、常成员函数、常数据成员初始化、const T& 参数，
// 以及 print() 与 print() const 的重载选择。
#include <iostream>

class Temperature {
public:
    // 常数据成员 id 只能在构造函数的初始化列表中初始化
    Temperature(double celsius, int id) : celsius(celsius), id(id) {}

    double getCelsius() const { return celsius; }
    int getId() const { return id; }
    int getPrintCount() const { return printCount; }

    void setCelsius(double celsius) { this->celsius = celsius; }

    void print() {                       // 非 const 版本：可修改对象
        ++printCount;
        std::cout << "[非 const print] id=" << id
                  << " 温度=" << celsius << "C\n";
    }

    void print() const {                 // const 版本：承诺不修改对象
        std::cout << "[const print] id=" << id
                  << " 温度=" << celsius << "C\n";
    }

private:
    double celsius;
    const int id;                        // 常数据成员，每个对象一份
    int printCount = 0;
};

// const T& 参数：不拷贝、可接受常对象和临时对象、保证不修改实参
void show(const Temperature& t) {
    t.print();                           // 常引用只能调用 const 成员函数
}

int main() {
    Temperature t1(25.5, 1);
    const Temperature t2(30.0, 2);       // 常对象

    t1.print();                          // 非 const 对象优先选非 const 版本
    t1.print();
    std::cout << "t1.printCount = " << t1.getPrintCount() << '\n';

    t2.print();                          // 常对象只能选 const 版本
    show(t1);                            // 用 const T& 绑定非 const 对象
    show(t2);                            // 用 const T& 绑定常对象

    t1.setCelsius(26.0);                 // 非 const 对象可以修改
    std::cout << "t1 修改后温度 = " << t1.getCelsius() << "C\n";
    std::cout << "t2 温度仍为 = " << t2.getCelsius() << "C\n";

    // t2.setCelsius(31.0);              // 编译错误：常对象不能调用非 const 成员
    // t2.printCount = 1;                // 编译错误：private 且常对象不可改
    return 0;
}

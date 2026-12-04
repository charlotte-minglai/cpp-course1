// 演示 C++ 的五种作用域：文件作用域、命名空间作用域、块作用域、
// 类作用域、函数作用域（另外顺带展示函数原型作用域）。
#include <iostream>

int globalValue = 100;                 // 文件作用域（全局作用域）

namespace demo {                       // 命名空间作用域
int globalValue = 200;
}

struct Box {                           // 类作用域
    static int count;                  // 静态数据成员属于类作用域
    int value;
    explicit Box(int v) : value(v) {}
    int get() const { return value; }  // 成员函数名也在类作用域中
};

int Box::count = 7;

void prototype(int x);                 // 函数原型作用域：形参 x 只在声明内可见

void prototype(int) {}                 // 定义中可以不写形参名

int main() {
    std::cout << "全局变量 ::globalValue = " << ::globalValue << '\n';
    std::cout << "命名空间 demo::globalValue = " << demo::globalValue << '\n';
    std::cout << "类静态成员 Box::count = " << Box::count << '\n';

    int globalValue = 300;             // 块作用域，遮蔽全局变量
    std::cout << "main 块中的 globalValue = " << globalValue << '\n';
    std::cout << "被遮蔽后仍可用 :: 访问全局值 = " << ::globalValue << '\n';

    {
        int globalValue = 400;         // 内层块作用域
        std::cout << "内层块中的 globalValue = " << globalValue << '\n';
    }

    for (int i = 0; i < 3; ++i) {      // i 的作用域是 for 语句（语句作用域）
        std::cout << "for 语句作用域 i = " << i << '\n';
    }

    int jumps = 0;
    goto end;                          // 标签具有函数作用域，可在函数内任意跳转
    jumps = 999;                       // 被跳过，不会执行
end:
    std::cout << "goto 跳转后 jumps = " << jumps << "（函数作用域标签）\n";

    Box b(42);
    std::cout << "对象 b 的成员 value = " << b.get() << '\n';
    return 0;
}

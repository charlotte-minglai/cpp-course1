// 宏与函数的对比：处理阶段、类型检查、求值次数、作用域与调试
#include <iostream>
#include <string>

#define SQUARE_BAD(x) x * x          // 没有给参数加括号
#define SQUARE(x) ((x) * (x))        // 加了括号，但仍是文本替换

inline int square(int x) { return x * x; }

int bump() {                         // 每次调用返回 1、2、3……
    static int n = 0;
    return ++n;
}

int main() {
    std::cout << "1) 优先级陷阱：\n";
    std::cout << "   SQUARE_BAD(1 + 2) = " << SQUARE_BAD(1 + 2)
              << "（展开成 1 + 2 * 1 + 2）\n";
    std::cout << "   SQUARE(1 + 2)     = " << SQUARE(1 + 2) << "\n";
    std::cout << "   square(1 + 2)     = " << square(1 + 2) << "\n";

    std::cout << "2) 求值次数：\n";
    std::cout << "   SQUARE(bump())    = " << SQUARE(bump())
              << "（bump 被调用两次）\n";
    std::cout << "   square(bump())    = " << square(bump())
              << "（bump 只调用一次）\n";

    std::cout << "3) 类型：\n";
    std::cout << "   SQUARE(2.5)       = " << SQUARE(2.5) << "（宏对 double 也直接展开）\n";
    std::cout << "   square(2.5)       = " << square(2.5) << "（int 形参截断为 2）\n";

    std::cout << "4) 作用域与调试：\n";
    std::cout << "   宏在预处理阶段替换，没有类型、没有作用域，调试器看不到 SQUARE；\n";
    std::cout << "   square 是真正的函数，有类型检查、可设断点、受命名空间约束。\n";

#undef SQUARE
    // SQUARE(3) 在此处已不可用；函数 square 仍然可用。
    std::cout << "   #undef 后 square(3) 仍可用 = " << square(3) << "\n";
    return 0;
}

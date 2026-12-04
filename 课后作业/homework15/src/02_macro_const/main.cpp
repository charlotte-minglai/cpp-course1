// 演示 #define 宏常量与 const 常量的区别：类型、作用域、可否重定义、替换行为。
#include <iostream>

#define MAX 100
#define SQUARE(x) x * x          // 故意不加括号，展示文本替换陷阱
const int kMax = 100;

namespace demo {
const int kMaxDemo = 200;        // 宏会无视命名空间，const 有真正的作用域
}

int square(int x) { return x * x; }

int main() {
    std::cout << "宏 MAX = " << MAX << '\n';
    std::cout << "const kMax = " << kMax
              << "，sizeof(kMax) = " << sizeof(kMax) << '\n';
    std::cout << "const 变量有地址 &kMax = " << &kMax << '\n';
    std::cout << "命名空间内 demo::kMaxDemo = " << demo::kMaxDemo << '\n';

    std::cout << "SQUARE(1 + 2) = " << SQUARE(1 + 2)
              << "（展开为 1 + 2 * 1 + 2）\n";
    std::cout << "函数 square(1 + 2) = " << square(1 + 2) << '\n';

    // const 常量不能重定义；宏可以 #undef 后重新定义
#undef MAX
#define MAX 999
    std::cout << "#undef 后重新定义 MAX = " << MAX << '\n';
    return 0;
}

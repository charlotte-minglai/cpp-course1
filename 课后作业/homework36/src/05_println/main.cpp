#include <iostream>
#include <string>

// 递归终止：没有参数时什么也不打印。
void printLn() {
}

// 把 print 改造为 printLn：每层先打印“层号 + 缩进”，再打印当前参数。
// sizeof...(Rest) 在编译期得到剩余参数个数，于是：
//   层号 = 剩余参数个数 + 1（最外层最大，最内层为 1）
//   缩进 = 剩余参数个数 * 2 个空格，参数越多层越靠外。
template <class T, class... Rest>
void printLn(const T& first, const Rest&... rest) {
    constexpr std::size_t remaining = sizeof...(Rest);
    std::cout << std::string(remaining * 2, ' ')
              << "第 " << (remaining + 1) << " 项: " << first << '\n';
    printLn(rest...);
}

int main() {
    std::cout << "挑战题 5：printLn —— 每层打印带编号（sizeof...）\n\n";

    std::cout << "printLn(10, 3.14, \"hello\", 'A')\n";
    printLn(10, 3.14, "hello", 'A');

    std::cout << "\nprintLn(\"only\")\n";
    printLn("only");

    std::cout << "\nprintLn(1, 2, 3, 4)\n";
    printLn(1, 2, 3, 4);

    std::cout << "\nprintLn()\n";
    printLn();
    std::cout << "（无参数调用什么也不打印，递归在这里终止）\n";

    std::cout << "\n说明：sizeof...(Rest) 是编译期常量，不是运行期函数调用；\n"
                 "递归在编译期展开成 N 个重载调用，最后落到 printLn() 终止。\n"
                 "编号从外到内依次为 N, N-1, ..., 1，缩进也随层数递减。\n";
    return 0;
}

// 故意调用一个只声明、未定义的函数，用于演示链接错误。
// 编译（-c）能通过，链接阶段会失败。不要参与正常编译。
#include <iostream>

int undefinedHelper(int x);   // 只有声明，没有任何 .cpp 给出定义

int main() {
    std::cout << undefinedHelper(3) << std::endl;
    return 0;
}

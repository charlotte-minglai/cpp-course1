// 对比 -O0 与 -O2 下 inline 函数的汇编代码
// 生成汇编：
//   g++ -std=c++17 -O0 -S main.cpp -o inline_O0.s
//   g++ -std=c++17 -O2 -S main.cpp -o inline_O2.s
#include <iostream>

inline int imax(int a, int b) {
    return a > b ? a : b;
}

// caller 中调用 imax，便于观察是否出现 call 指令
int caller(int a, int b) {
    return imax(a, b) + 1;
}

int main() {
    std::cout << "caller(3, 7) = " << caller(3, 7) << '\n';
    return 0;
}

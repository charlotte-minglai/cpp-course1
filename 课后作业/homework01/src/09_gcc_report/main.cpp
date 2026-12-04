// 阅读 GCC 编译报告：观察 square() 被内联、slow() 因 noinline 保留。
// 生成报告：
//   g++ -std=c++17 -O2 -fdump-tree-all main.cpp -o app.exe
//   g++ -std=c++17 -O2 -ftime-report main.cpp -o app.exe
// 关键文件：main.cpp.*t.einline、main.cpp.*t.optimized
#include <iostream>

inline int square(int x) {
    return x * x;
}

__attribute__((noinline)) int slow(int x) {
    volatile int t = x;
    return t * t;
}

int caller(int x) {
    return square(x) + slow(x);
}

int main() {
    std::cout << "caller(5) = " << caller(5) << '\n';
    return 0;
}

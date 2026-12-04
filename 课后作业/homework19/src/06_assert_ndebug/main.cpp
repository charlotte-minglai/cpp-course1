// 进阶题 6：assert 只在调试期生效的原因（NDEBUG 宏）
#include <iostream>
#include <cassert>
using namespace std;

int divide(int a, int b) {
    // assert 是宏；定义 NDEBUG 后整个表达式被替换成 ((void)0)
    assert(b != 0 && "除数不能为 0");
    return a / b;
}

int main() {
#ifdef NDEBUG
    cout << "本次编译定义了 NDEBUG：assert 已被预处理移除" << endl;
#else
    cout << "本次编译未定义 NDEBUG：assert 生效" << endl;
#endif

    cout << "10 / 2 = " << divide(10, 2) << endl;

    int x = 3;
    assert(x > 0);
    cout << "assert(x > 0) 通过，程序继续执行" << endl;

    // 若写 assert(false)，调试版会输出文件名、行号和表达式并调用 abort()
    return 0;
}

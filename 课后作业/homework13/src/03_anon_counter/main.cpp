// 演示匿名命名空间实现“文件内私有计数器”：两个 .cpp 各有一份 counter，
// 链接时不会发生重定义冲突。
#include <iostream>

void bumpA();
int getA();
const int* addressA();

void bumpB();
int getB();
const int* addressB();

int main() {
    bumpA();
    bumpA();
    bumpA();
    bumpB();

    std::cout << "文件 A 的计数器 = " << getA() << '\n';
    std::cout << "文件 B 的计数器 = " << getB() << '\n';
    std::cout << "A 的 counter 地址 = " << addressA() << '\n';
    std::cout << "B 的 counter 地址 = " << addressB() << '\n';
    std::cout << "两份 counter 地址不同，说明各自是独立的文件内私有变量\n";
    return 0;
}

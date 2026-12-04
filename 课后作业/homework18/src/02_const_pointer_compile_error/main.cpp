// 基础题 2：const int* p 与 int* const p 的区别（故意制造编译错误）
#include <iostream>
using namespace std;

int main() {
    int i = 1;
    int j = 2;

    // const int* p1：指向常量的指针，不能通过 p1 修改目标
    const int* p1 = &i;
    *p1 = 10;       // 错误 1：assignment of read-only location

    // int* const p2：常量指针，指针本身不能改指向
    int* const p2 = &i;
    p2 = &j;        // 错误 2：assignment of read-only variable 'p2'

    // 正确的用法（如果去掉上面两行错误代码）：
    // p1 = &j;      // 可以改指向
    // *p2 = 10;     // 可以改目标的值
    cout << *p1 << ' ' << *p2 << endl;
    return 0;
}

// 编程练习 6-17：使用指针时应避免“野指针”
// 原程序的 int *p; *p = 9; 中，p 未初始化，指向不确定的地址；
// 通过它写内存是未定义行为。改正方法是先让 p 指向一个真实存在的对象，
// 或者用 new 申请一块内存并在使用后 delete。
#include <iostream>
using namespace std;

int main()
{
    int value = 0;
    int *p = &value; // p 指向一个确实存在的 int 对象

    *p = 9; // 通过指针修改 value
    cout << "the value at p:" << *p << endl;
    cout << "value = " << value << endl;
    return 0;
}

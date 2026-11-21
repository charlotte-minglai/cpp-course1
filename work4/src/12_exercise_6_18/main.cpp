// 编程练习 6-18：new 申请的内存必须 delete
// 原程序 fn1 中 int *p = new int(5); 只返回 *p，指针 p 随函数结束而丢失，
// 这块堆内存再也没有机会释放，造成内存泄漏。
#include <iostream>
using namespace std;

int fn1()
{
    int *p = new int(5);
    int value = *p; // 先把值取出来
    delete p;       // 再释放动态内存，p 不会泄漏
    p = nullptr;
    return value;
}

int main()
{
    int a = fn1();
    cout << "the value of a is:" << a << endl;
    return 0;
}

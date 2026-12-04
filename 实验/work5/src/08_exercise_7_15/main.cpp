// 7-15：多继承对象经过 void* 再 static_cast 到 Base2*，结果是否正确？
// 错误原因：static_cast 从 void* 转回 Base2* 不会做子对象地址调整，
// pb 指向的是 Derived 的起始地址（Base1 子对象），不是 Base2 子对象。
#include <iostream>
using namespace std;

struct Base1 { int x; };
struct Base2 { float y; };
struct Derived : Base1, Base2 { };

void wrongDemo()
{
    Derived *pd = new Derived;
    pd->x = 1;
    pd->y = 2.0f;

    void *pv = pd;
    Base2 *pb = static_cast<Base2 *>(pv);   // 没有地址调整

    cout << "错误转换: pd->y=" << pd->y
         << ", pb->y=" << pb->y << endl;

    delete pd;              // 注意：不能 delete pb，它不是 new 返回的指针
}

void rightDemo()
{
    Derived *pd = new Derived;
    pd->x = 1;
    pd->y = 2.0f;

    Base2 *pb = pd;         // 隐式向上转型，编译器自动调整到 Base2 子对象

    cout << "正确转换: pd->y=" << pd->y
         << ", pb->y=" << pb->y << endl;

    delete pd;              // 删除最派生对象
}

int main()
{
    wrongDemo();
    rightDemo();
    cin.ignore();
    return 0;
}

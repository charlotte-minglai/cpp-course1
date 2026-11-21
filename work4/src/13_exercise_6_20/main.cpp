// 编程练习 6-20：测试 SimpleCircle 类
#include <iomanip>
#include <iostream>
#include "SimpleCircle.h"
using namespace std;

void show(const char *name, const SimpleCircle &c)
{
    cout << name << ": radius = " << c.getRadius()
         << ", area = " << c.getArea()
         << ", circumference = " << c.getCircumference() << endl;
}

int main()
{
    cout << fixed << setprecision(4);

    SimpleCircle c1(5);
    show("c1", c1);

    // 复制构造：深复制，c2 有自己的一份半径
    SimpleCircle c2(c1);
    c2.setRadius(10);
    show("c2 after copy and setRadius(10)", c2);
    show("c1 is unchanged", c1);

    // 赋值：同样只复制值，不共享同一块内存
    SimpleCircle c3;
    c3 = c1;
    c3.setRadius(20);
    show("c3 after assignment and setRadius(20)", c3);
    show("c1 is still unchanged", c1);

    return 0;
}

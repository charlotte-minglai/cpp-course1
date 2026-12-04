// 进阶题 4：为 ArrayOfPoints 添加复制构造函数，防止浅拷贝双释放
#include <iostream>
#include "ArrayOfPoints.h"
using namespace std;

int main() {
    cout << "=== 创建 a(3) ===" << endl;
    ArrayOfPoints a(3);
    for (int i = 0; i < a.size(); ++i) {
        a[i].setX(i + 1);
        a[i].setY((i + 1) * 10);
    }
    cout << "a = ";
    for (int i = 0; i < a.size(); ++i) {
        cout << "(" << a[i].getX() << "," << a[i].getY() << ") ";
    }
    cout << endl;

    cout << "=== 拷贝构造 b(a)，深拷贝 3 个 Point ===" << endl;
    ArrayOfPoints b(a);

    b[0].setX(100);
    cout << "修改 b[0].x = 100 后：" << endl;
    cout << "  a[0] = (" << a[0].getX() << "," << a[0].getY()
         << ")（不受影响，说明是深拷贝）" << endl;
    cout << "  b[0] = (" << b[0].getX() << "," << b[0].getY() << ")" << endl;

    cout << "=== 拷贝赋值 c = b ===" << endl;
    ArrayOfPoints c(1);
    c = b;
    cout << "  c.size() = " << c.size() << "，c[0] = ("
         << c[0].getX() << "," << c[0].getY() << ")" << endl;

    cout << "=== 离开作用域，a、b、c 依次析构 ===" << endl;
    return 0;
}

// 进阶题 ④：含 protected 数据成员的 Shape 基类设计
#include <iostream>

#include "Circle.h"
#include "Rectangle.h"
#include "Shape.h"

using namespace std;

int main() {
    Circle c(2.0);
    c.print();
    c.setRadius(3.0);
    c.print();

    Rectangle r(2.0, 3.0);
    r.print();
    r.setSize(4.0, 5.0);
    r.print();

    // 基类只读接口：外部不能写 area，但可以读
    Shape *ps = &c;
    cout << "\nthrough Shape*: " << ps->getName()
         << ", area=" << ps->getArea() << endl;
    ps->print();                 // Shape::print 读取的是派生类更新后的 area

    return 0;
}

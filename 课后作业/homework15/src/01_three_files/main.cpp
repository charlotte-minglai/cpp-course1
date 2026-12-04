// 主程序：只包含头文件，链接 point.cpp 提供的实现。
#include "point.h"

#include <iomanip>
#include <iostream>

int main() {
    Point p(3.0, 4.0);
    Point q = Point::origin();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "p = (" << p.x() << ", " << p.y() << ")\n";
    std::cout << "q = (" << q.x() << ", " << q.y() << ")\n";
    std::cout << "p 到 q 的距离 = " << p.distanceTo(q) << '\n';

    p.move(1.0, -1.0);
    std::cout << "p 移动后 = (" << p.x() << ", " << p.y() << ")\n";
    std::cout << "移动后 p 到 q 的距离 = " << p.distanceTo(q) << '\n';
    return 0;
}

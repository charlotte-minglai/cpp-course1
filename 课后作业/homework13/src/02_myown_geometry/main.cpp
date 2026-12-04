// 设计 myown::geometry 命名空间，提供 area / volume 两组重载函数，
// 并演示访问命名空间成员的三种方式。
#include <iomanip>
#include <iostream>

namespace myown {
namespace geometry {

constexpr double PI = 3.14159265358979323846;

// 圆面积
double area(double radius) {
    return PI * radius * radius;
}

// 矩形面积
double area(double width, double height) {
    return width * height;
}

// 圆柱体积
double volume(double radius, double height) {
    return PI * radius * radius * height;
}

// 长方体体积
double volume(double length, double width, double height) {
    return length * width * height;
}

} // namespace geometry
} // namespace myown

int main() {
    std::cout << std::fixed << std::setprecision(4);

    // 方式一：作用域解析运算符完全限定
    std::cout << "圆 r=2 面积: " << myown::geometry::area(2.0) << '\n';
    std::cout << "矩形 3x4 面积: " << myown::geometry::area(3.0, 4.0) << '\n';

    // 方式二：using 声明，只引入单个名字
    using myown::geometry::volume;
    std::cout << "圆柱 r=2,h=5 体积: " << volume(2.0, 5.0) << '\n';
    std::cout << "长方体 2x3x4 体积: " << volume(2.0, 3.0, 4.0) << '\n';

    // 方式三：命名空间别名 + using 指令
    namespace geo = myown::geometry;
    {
        using namespace geo;
        std::cout << "别名 geo 下圆 r=1 面积: " << area(1.0) << '\n';
        std::cout << "PI = " << PI << '\n';
    }
    return 0;
}

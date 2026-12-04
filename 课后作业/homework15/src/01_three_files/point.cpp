// 实现文件：包含自己的头文件，给出成员函数的定义。
#include "point.h"

#include <cmath>

Point::Point(double x, double y) : x_(x), y_(y) {}

double Point::x() const { return x_; }

double Point::y() const { return y_; }

void Point::move(double dx, double dy) {
    x_ += dx;
    y_ += dy;
}

double Point::distanceTo(const Point& other) const {
    double dx = x_ - other.x_;
    double dy = y_ - other.y_;
    return std::sqrt(dx * dx + dy * dy);
}

Point Point::origin() {
    return Point(0.0, 0.0);
}

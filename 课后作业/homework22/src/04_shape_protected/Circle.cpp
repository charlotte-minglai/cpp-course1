#include "Circle.h"

namespace {
const double PI = 3.14159265358979323846;
}

Circle::Circle(double radius)
    : Shape("Circle", PI * radius * radius), radius(radius) {}

void Circle::setRadius(double r) {
    radius = r;
    area = PI * r * r;      // 直接使用基类 protected 成员维护缓存
}

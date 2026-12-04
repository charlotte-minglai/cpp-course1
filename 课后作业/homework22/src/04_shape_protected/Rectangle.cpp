#include "Rectangle.h"

Rectangle::Rectangle(double width, double height)
    : Shape("Rectangle", width * height), width(width), height(height) {}

void Rectangle::setSize(double w, double h) {
    width = w;
    height = h;
    area = w * h;           // 直接使用基类 protected 成员维护缓存
}

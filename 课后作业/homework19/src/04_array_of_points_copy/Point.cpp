#include "Point.h"
#include <iostream>

int Point::alive_ = 0;

Point::Point(int x, int y) : x_(x), y_(y) {
    ++alive_;
}

Point::Point(const Point& other) : x_(other.x_), y_(other.y_) {
    ++alive_;
    std::cout << "  拷贝构造 Point(" << x_ << "," << y_ << ")" << std::endl;
}

Point::~Point() {
    --alive_;
    std::cout << "  析构 Point(" << x_ << "," << y_ << ")，存活 "
              << alive_ << std::endl;
}

int Point::getX() const { return x_; }
int Point::getY() const { return y_; }
void Point::setX(int x) { x_ = x; }
void Point::setY(int y) { y_ = y; }
int Point::alive() { return alive_; }

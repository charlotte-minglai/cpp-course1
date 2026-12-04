#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "Shape.h"

class Rectangle : public Shape {
public:
    Rectangle(double width, double height);
    void setSize(double width, double height);   // 同步更新基类 area
    double getWidth() const { return width; }
    double getHeight() const { return height; }

private:
    double width;
    double height;
};

#endif

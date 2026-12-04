#ifndef CIRCLE_H
#define CIRCLE_H

#include "Shape.h"

class Circle : public Shape {
public:
    explicit Circle(double radius);
    void setRadius(double radius);          // 修改半径时同步更新基类 area
    double getRadius() const { return radius; }

private:
    double radius;
};

#endif

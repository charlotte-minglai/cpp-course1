#ifndef ARRAY_OF_POINTS_H
#define ARRAY_OF_POINTS_H

#include "Point.h"

class ArrayOfPoints {
public:
    explicit ArrayOfPoints(int n);
    ArrayOfPoints(const ArrayOfPoints& other);             // 深拷贝构造
    ArrayOfPoints& operator=(const ArrayOfPoints& other);  // 深拷贝赋值
    ~ArrayOfPoints();

    int size() const;
    Point& operator[](int i);
    const Point& operator[](int i) const;

private:
    Point* points_;
    int size_;
};

#endif

// 头文件：只放声明（类定义、函数原型、模板、inline 函数、常量），不放普通定义。
#ifndef POINT_H_
#define POINT_H_

class Point {
public:
    Point(double x = 0.0, double y = 0.0);
    double x() const;
    double y() const;
    void move(double dx, double dy);
    double distanceTo(const Point& other) const;
    static Point origin();

private:
    double x_;
    double y_;
};

#endif // POINT_H_

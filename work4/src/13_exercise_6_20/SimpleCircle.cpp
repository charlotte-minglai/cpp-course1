// 编程练习 6-20：SimpleCircle 简单圆类的实现
#include "SimpleCircle.h"

const double SimpleCircle::PI = 3.14159265358979323846;

// 构造函数：动态分配一个 int 存放半径
SimpleCircle::SimpleCircle(int radius) : itsRadius(new int(radius))
{
}

// 复制构造函数：为新对象重新分配内存，复制半径的值（深复制）
SimpleCircle::SimpleCircle(const SimpleCircle &other)
    : itsRadius(new int(*other.itsRadius))
{
}

// 赋值运算符：两个对象都已经有 itsRadius，直接复制所指的值即可
SimpleCircle &SimpleCircle::operator=(const SimpleCircle &other)
{
    if (this != &other) // 防止自赋值
        *itsRadius = *other.itsRadius;
    return *this;
}

// 析构函数：释放动态分配的半径
SimpleCircle::~SimpleCircle()
{
    delete itsRadius;
}

void SimpleCircle::setRadius(int radius)
{
    *itsRadius = radius;
}

int SimpleCircle::getRadius() const
{
    return *itsRadius;
}

double SimpleCircle::getArea() const
{
    return PI * (*itsRadius) * (*itsRadius);
}

double SimpleCircle::getCircumference() const
{
    return 2 * PI * (*itsRadius);
}

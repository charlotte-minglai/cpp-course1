// 编程练习 6-20：SimpleCircle 简单圆类
#ifndef SIMPLECIRCLE_H
#define SIMPLECIRCLE_H

class SimpleCircle
{
public:
    SimpleCircle(int radius = 0);                  // 构造函数
    SimpleCircle(const SimpleCircle &other);       // 复制构造函数（深复制）
    SimpleCircle &operator=(const SimpleCircle &other); // 赋值运算符
    ~SimpleCircle();                               // 析构函数

    void setRadius(int radius);
    int getRadius() const;
    double getArea() const;
    double getCircumference() const;

private:
    int *itsRadius;              // 指向半径值的指针
    static const double PI;      // 圆周率
};

#endif // SIMPLECIRCLE_H

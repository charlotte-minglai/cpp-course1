// 编程练习 8-6：抽象类 Shape 与 Rectangle、Circle
#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

const double PI = 3.14159265358979323846;

// 抽象基类：面积、周长都是纯虚函数
class Shape
{
public:
    virtual double getArea() const = 0;  // 计算面积
    virtual double getPerim() const = 0; // 计算周长
    virtual ~Shape() {}
};

// 矩形
class Rectangle : public Shape
{
private:
    double width;
    double height;

public:
    Rectangle(double width, double height)
        : width(width), height(height) {}
    double getArea() const override { return width * height; }
    double getPerim() const override { return 2 * (width + height); }
};

// 圆
class Circle : public Shape
{
private:
    double radius;

public:
    explicit Circle(double radius) : radius(radius) {}
    double getArea() const override { return PI * radius * radius; }
    double getPerim() const override { return 2 * PI * radius; }
};

int main()
{
    Rectangle rect(4, 3);
    Circle circle(2);

    cout << fixed << setprecision(4);
    cout << "通过具体对象调用：" << endl;
    cout << "矩形(4 x 3): 面积=" << rect.getArea()
         << " 周长=" << rect.getPerim() << endl;
    cout << "圆(半径 2): 面积=" << circle.getArea()
         << " 周长=" << circle.getPerim() << endl;

    // 通过基类指针统一处理不同的图形，运行时动态绑定到各自的版本
    Shape *shapes[] = {&rect, &circle};
    const int n = sizeof(shapes) / sizeof(Shape *);
    cout << "通过 Shape 基类指针调用（动态绑定）：" << endl;
    for (int i = 0; i < n; ++i)
    {
        cout << "shapes[" << i << "]: 面积=" << shapes[i]->getArea()
             << " 周长=" << shapes[i]->getPerim() << endl;
    }

    return 0;
}

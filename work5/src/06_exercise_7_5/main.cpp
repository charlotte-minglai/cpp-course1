// 7-5：基类 Shape，派生 Rectangle、Circle，再由 Rectangle 派生 Square
// 本讲只讲继承，getArea 不声明为 virtual，通过具体对象调用。
#include <iostream>
#include <iomanip>
using namespace std;

class Shape {
public:
    Shape() {}
    double getArea() const { return 0.0; }   // 基类的通用实现
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    double getArea() const { return width * height; }
protected:
    double width;
    double height;
};

class Circle : public Shape {
public:
    Circle(double r) : radius(r) {}
    double getArea() const { return 3.14159265358979 * radius * radius; }
private:
    double radius;
};

class Square : public Rectangle {
public:
    Square(double side) : Rectangle(side, side) {}
};

int main()
{
    Rectangle rect(4, 3);
    Circle cir(2);
    Square sq(5);

    cout << fixed << setprecision(4);
    cout << "矩形(4 x 3)面积: " << rect.getArea() << endl;
    cout << "圆(半径 2)面积: " << cir.getArea() << endl;
    cout << "正方形(边长 5)面积: " << sq.getArea() << endl;

    cin.ignore();
    return 0;
}

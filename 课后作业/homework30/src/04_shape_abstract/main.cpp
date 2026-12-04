// 设计抽象类 Shape：getArea()、getPerim() 为纯虚函数，派生 Rectangle / Circle。
// 用基类指针容器统一管理，演示多态求面积、周长以及虚析构。
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

class Shape {
public:
    virtual ~Shape() {}                             // 虚析构：delete Shape* 时能调到派生类析构
    virtual double getArea() const = 0;             // 纯虚函数
    virtual double getPerim() const = 0;            // 纯虚函数
    virtual const char *name() const = 0;           // 纯虚函数
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    double getArea() const override { return width * height; }
    double getPerim() const override { return 2.0 * (width + height); }
    const char *name() const override { return "Rectangle"; }

private:
    double width;
    double height;
};

class Circle : public Shape {
public:
    explicit Circle(double r) : radius(r) {}
    double getArea() const override { return kPi * radius * radius; }
    double getPerim() const override { return 2.0 * kPi * radius; }
    const char *name() const override { return "Circle"; }

private:
    static const double kPi;  // 类内声明，类外定义
    double radius;
};

const double Circle::kPi = 3.14159265358979323846;

int main() {
    vector<Shape *> shapes;
    shapes.push_back(new Rectangle(3.0, 4.0));
    shapes.push_back(new Circle(2.0));
    shapes.push_back(new Rectangle(1.5, 2.5));

    cout << fixed << setprecision(4);
    double totalArea = 0.0;
    double totalPerim = 0.0;
    for (size_t i = 0; i < shapes.size(); ++i) {
        const double area = shapes[i]->getArea();
        const double perim = shapes[i]->getPerim();
        totalArea += area;
        totalPerim += perim;
        cout << i + 1 << ". " << shapes[i]->name()
             << "：面积 = " << area << "，周长 = " << perim << endl;
    }
    cout << "合计：面积 = " << totalArea << "，周长 = " << totalPerim << endl;

    // 通过抽象基类指针释放，依赖虚析构函数
    for (size_t i = 0; i < shapes.size(); ++i) {
        delete shapes[i];
    }
    shapes.clear();

    cout << "所有对象已通过 Shape* 安全释放。" << endl;
    return 0;
}

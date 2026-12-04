// 习题 8-6：设计抽象类 Shape，getArea()、getPerim() 为纯虚函数，
// 派生 Rectangle、Circle，用 Shape* 测试面积/周长，并验证虚析构。
//
// 说明：第 30 次作业第 4 题已经按同一题意实现过一版（使用 vector<Shape*>）；
// 这里按教材习题 8-6 的完整要求再实现一版，改为 new/delete 逐个测试，
// 并打印构造/析构顺序，重点验证“抽象类指针 + 虚析构”的释放安全性。
#include <iomanip>
#include <iostream>

using namespace std;

class Shape {
public:
    Shape() { cout << "  Shape 构造" << endl; }
    virtual ~Shape() { cout << "  Shape 析构" << endl; }

    virtual double getArea() const = 0;   // 纯虚函数
    virtual double getPerim() const = 0;  // 纯虚函数
    virtual const char *name() const = 0;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width(w), height(h) {
        cout << "  Rectangle 构造" << endl;
    }
    ~Rectangle() override { cout << "  Rectangle 析构" << endl; }

    double getArea() const override { return width * height; }
    double getPerim() const override { return 2.0 * (width + height); }
    const char *name() const override { return "Rectangle"; }

private:
    double width;
    double height;
};

class Circle : public Shape {
public:
    explicit Circle(double r) : radius(r) { cout << "  Circle 构造" << endl; }
    ~Circle() override { cout << "  Circle 析构" << endl; }

    double getArea() const override { return kPi * radius * radius; }
    double getPerim() const override { return 2.0 * kPi * radius; }
    const char *name() const override { return "Circle"; }

private:
    static const double kPi;
    double radius;
};

const double Circle::kPi = 3.14159265358979323846;

void show(const Shape *s) {
    cout << fixed << setprecision(4);
    cout << s->name() << "：面积 = " << s->getArea()
         << "，周长 = " << s->getPerim() << endl;
}

int main() {
    // Shape shape;  // 错误：抽象类不能实例化

    cout << "--- Circle(5) ---" << endl;
    Shape *p = new Circle(5.0);
    show(p);
    delete p;  // 虚析构：先 Circle::~Circle，再 Shape::~Shape

    cout << "--- Rectangle(4, 6) ---" << endl;
    p = new Rectangle(4.0, 6.0);
    show(p);
    delete p;

    cout << "--- 通过基类指针统一调用，行为由动态类型决定 ---" << endl;
    return 0;
}

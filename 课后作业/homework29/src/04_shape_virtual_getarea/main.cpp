// 在第 7 章 Shape/Rectangle 体系上加入虚函数 getArea() 并测试
// 测试点：基类指针数组的动态绑定、引用调用、对象切片后的静态绑定。
#include <iomanip>
#include <iostream>

using namespace std;

class Shape {
public:
    virtual ~Shape() {}  // 基类析构必须是虚函数，delete 基类指针才安全

    // 虚函数：派生类按自己的形状重写
    virtual double getArea() const { return 0.0; }

    virtual const char *name() const { return "Shape"; }
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width(w), height(h) {}

    double getArea() const override { return width * height; }

    const char *name() const override { return "Rectangle"; }

private:
    double width;
    double height;
};

// 正方形继承矩形，只改构造与名字，getArea 继续复用 Rectangle 的实现
class Square : public Rectangle {
public:
    explicit Square(double side) : Rectangle(side, side) {}
    const char *name() const override { return "Square"; }
};

// 统一按基类指针处理，不关心具体是哪种形状
void printArea(const Shape *s) {
    const double area = s->getArea();  // 先取出结果，避免与后续 << 的求值顺序纠缠
    cout << s->name() << " 的面积 = " << fixed << setprecision(2) << area << endl;
}

int main() {
    Rectangle rect(3.0, 4.0);
    Square sq(2.5);
    Shape shape;  // Shape 自身不是抽象类，可以直接定义对象

    cout << "--- 1. 基类指针数组：动态绑定 ---" << endl;
    Shape *shapes[3] = {&rect, &sq, &shape};
    for (int i = 0; i < 3; ++i) {
        printArea(shapes[i]);
    }

    cout << "--- 2. 基类引用：动态绑定 ---" << endl;
    const Shape &ref = rect;
    cout << "ref 的实际类型 = " << ref.name() << "，面积 = " << ref.getArea() << endl;

    cout << "--- 3. 对象切片：静态绑定 ---" << endl;
    Shape sliced = rect;  // 只复制 Shape 子对象，派生部分被切掉
    cout << "sliced 的实际类型 = " << sliced.name() << "，面积 = " << sliced.getArea() << endl;
    cout << "(sliced 是真正的 Shape 对象，虚调用也只能进入 Shape::getArea)" << endl;

    cout << "--- 4. 直接对象调用 ---" << endl;
    cout << "rect.getArea() = " << rect.getArea() << endl;

    return 0;
}

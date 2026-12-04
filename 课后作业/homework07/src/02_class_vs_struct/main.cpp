// 必做题 4：class 与 struct 的关键差异实测
// 结论：默认访问权限和默认继承方式不同，其余能力完全一样。
#include <iostream>
#include <type_traits>

struct SPoint {
    int x;  // 默认 public
    int y;
};

class CPoint {
    int x;  // 默认 private
    int y;
};

// 默认继承：struct 是 public，class 是 private
struct Base {
    int value = 1;
};

struct SDerived : Base {};   // public 继承
class CDerived : Base {};    // private 继承

// 通过隐式转换判断继承方式：public 派生类指针可转基类指针
static_assert(std::is_convertible<SDerived*, Base*>::value, "struct 默认 public 继承");
static_assert(!std::is_convertible<CDerived*, Base*>::value, "class 默认 private 继承");

// 两者都能有成员函数、构造函数、访问控制
class CRect {
public:
    CRect(int w, int h) : width(w), height(h) {}
    int area() const { return width * height; }

private:
    int width;
    int height;
};

struct SRect {
    SRect(int w, int h) : width(w), height(h) {}
    int area() const { return width * height; }
    int width;
    int height;
};

int main() {
    SPoint sp{3, 4};
    std::cout << "struct SPoint 可直接访问：sp.x = " << sp.x << "，sp.y = " << sp.y << '\n';
    // CPoint cp{3, 4};  // 错误：class 默认 private，聚合初始化也不行

    std::cout << "sizeof(SPoint) = " << sizeof(SPoint)
              << "，sizeof(CPoint) = " << sizeof(CPoint) << "（布局相同）\n";

    SDerived sd;
    std::cout << "struct 默认 public 继承：sd.value = " << sd.value << '\n';

    CRect r1(3, 5);
    SRect r2(3, 5);
    std::cout << "class CRect 面积 = " << r1.area()
              << "，struct SRect 面积 = " << r2.area() << '\n';

    std::cout << "结论：class/struct 只差默认访问权限（private/public）\n"
              << "      和默认继承方式（private/public），其余语法能力相同。\n";
    return 0;
}

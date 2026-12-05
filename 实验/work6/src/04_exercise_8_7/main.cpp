// 编程练习 8-7：为 Point 类重载 ++ 和 --（前缀、后缀）
#include <iostream>
using namespace std;

class Point
{
private:
    int x;
    int y;

public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    // 前置 ++：先自增，返回自增后的对象本身（引用）
    Point &operator++()
    {
        ++x;
        ++y;
        return *this;
    }

    // 后缀 ++：先保存旧值，再自增，返回旧值（值）
    Point operator++(int)
    {
        Point old(*this);
        ++(*this);
        return old;
    }

    // 前置 --
    Point &operator--()
    {
        --x;
        --y;
        return *this;
    }

    // 后缀 --
    Point operator--(int)
    {
        Point old(*this);
        --(*this);
        return old;
    }

    void show() const { cout << "(" << x << ", " << y << ")"; }
};

int main()
{
    Point p(3, 4);
    cout << "初始 p = ";
    p.show();
    cout << endl;

    cout << "++p 的返回值 = ";
    (++p).show();
    cout << "，之后 p = ";
    p.show();
    cout << endl;

    cout << "p++ 的返回值 = ";
    (p++).show();
    cout << "，之后 p = ";
    p.show();
    cout << endl;

    cout << "--p 的返回值 = ";
    (--p).show();
    cout << "，之后 p = ";
    p.show();
    cout << endl;

    cout << "p-- 的返回值 = ";
    (p--).show();
    cout << "，之后 p = ";
    p.show();
    cout << endl;

    // 前缀返回引用，可以直接接着自增；后缀返回的是临时值
    Point q(1, 1);
    Point r = ++q;
    cout << "q = ";
    q.show();
    cout << "，r = ++q = ";
    r.show();
    cout << "（前缀：q 与 r 相同）" << endl;

    Point s = q++;
    cout << "q = ";
    q.show();
    cout << "，s = q++ = ";
    s.show();
    cout << "（后缀：s 为旧值）" << endl;

    return 0;
}

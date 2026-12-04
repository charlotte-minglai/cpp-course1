// 进阶题 5：把例 6-17 的动态对象数组改用 unique_ptr<Point[]> 重写
#include <iostream>
#include <memory>
using namespace std;

struct Point {
    int x;
    int y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    ~Point() {
        cout << "  析构 Point(" << x << "," << y << ")" << endl;
    }
};

int main() {
    cout << "=== unique_ptr<Point[]> 管理动态对象数组 ===" << endl;
    {
        unique_ptr<Point[]> pts(new Point[3]);
        pts[0].x = 1;  pts[0].y = 2;
        pts[1].x = 3;  pts[1].y = 4;
        pts[2].x = 5;  pts[2].y = 6;

        cout << "元素：";
        for (int i = 0; i < 3; ++i) {
            cout << "(" << pts[i].x << "," << pts[i].y << ") ";
        }
        cout << endl;
        cout << "离开作用域，unique_ptr 自动对数组执行 delete[]" << endl;
    }
    cout << "无需手写 delete[]，也没有浅拷贝/双释放风险" << endl;

    // unique_ptr 独占所有权，下面的拷贝无法通过编译：
    // unique_ptr<Point[]> q = pts;
    // 需要转移所有权时用 std::move(pts)
    return 0;
}

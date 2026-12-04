// 进阶题 5：对象数组存 10 个 Point，统计第一象限的点
#include <iostream>
using namespace std;

struct Point {
    int x;
    int y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
};

int main() {
    Point pts[10] = {
        Point(1, 2), Point(-3, 4), Point(0, 5), Point(-2, -3), Point(6, 7),
        Point(8, -1), Point(0, 0), Point(9, 3), Point(-7, 1), Point(2, 0)
    };

    int count = 0;
    cout << "10 个点及其所在象限：" << endl;
    for (int i = 0; i < 10; ++i) {
        const Point& p = pts[i];
        bool firstQuadrant = (p.x > 0 && p.y > 0);
        if (firstQuadrant) {
            ++count;
        }
        cout << "P" << i << "(" << p.x << "," << p.y << ") ";
        if (firstQuadrant) {
            cout << "第一象限";
        } else if (p.x == 0 || p.y == 0) {
            cout << "在坐标轴上";
        } else {
            cout << "不在第一象限";
        }
        cout << endl;
    }
    cout << "处于第一象限的点的个数：" << count << endl;
    return 0;
}

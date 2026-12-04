// 进阶题 4：用 vector<Point> 重写例 6-18 的 ArrayOfPoints 主程序
#include <iostream>
#include <vector>
using namespace std;

struct Point {
    int x;
    int y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
};

// 保留原 ArrayOfPoints 的接口，但内部改用 vector，不再手写 new[]/delete[]
class ArrayOfPoints {
public:
    explicit ArrayOfPoints(int n) : points_(static_cast<size_t>(n)) {}

    Point& element(int i) { return points_.at(static_cast<size_t>(i)); }
    const Point& element(int i) const { return points_.at(static_cast<size_t>(i)); }
    int size() const { return static_cast<int>(points_.size()); }

    void push_back(const Point& p) { points_.push_back(p); }

private:
    vector<Point> points_;
};

int main() {
    ArrayOfPoints a(3);
    for (int i = 0; i < a.size(); ++i) {
        a.element(i) = Point(i + 1, (i + 1) * 10);
    }
    a.push_back(Point(4, 40));  // vector 可以方便地追加元素

    cout << "a.size() = " << a.size() << endl;
    cout << "元素：";
    for (int i = 0; i < a.size(); ++i) {
        cout << "(" << a.element(i).x << "," << a.element(i).y << ") ";
    }
    cout << endl;

    // 范围 for 直接遍历内部 vector 的写法（这里通过接口演示）
    cout << "下标访问第 0 个点：(" << a.element(0).x << "," << a.element(0).y << ")"
         << endl;
    return 0;
}

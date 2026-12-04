// 挑战题 7：用对象指针数组管理 5 个 Point，按 x 排序输出
#include <iostream>
#include <algorithm>
using namespace std;

struct Point {
    int x;
    int y;
};

int main() {
    Point pts[5] = {
        {3, 1}, {1, 4}, {5, 2}, {2, 5}, {4, 3}
    };

    // 指针数组：只保存 5 个对象的地址，不复制对象本身
    Point* ptr[5];
    for (int i = 0; i < 5; ++i) {
        ptr[i] = &pts[i];
    }

    cout << "原始对象顺序：";
    for (int i = 0; i < 5; ++i) {
        cout << "(" << pts[i].x << "," << pts[i].y << ") ";
    }
    cout << endl;

    // 排序的是指针数组，对象数组 pts 的物理顺序不变
    sort(ptr, ptr + 5, [](const Point* a, const Point* b) {
        return a->x < b->x;
    });

    cout << "按 x 升序输出：";
    for (int i = 0; i < 5; ++i) {
        cout << "(" << ptr[i]->x << "," << ptr[i]->y << ") ";
    }
    cout << endl;

    cout << "对象数组中 pts[0] 仍是：(" << pts[0].x << "," << pts[0].y << ")"
         << "，说明只重排了指针" << endl;
    return 0;
}

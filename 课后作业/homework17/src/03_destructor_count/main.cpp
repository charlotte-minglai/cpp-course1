// 基础题 3：对象数组删除时析构函数调用几次
#include <iostream>
using namespace std;

struct Tracked {
    int id;
    Tracked() : id(-1) {}
    ~Tracked() {
        cout << "  析构 Tracked#" << id << endl;
    }
};

int main() {
    cout << "=== 局部对象数组：5 个元素 ===" << endl;
    {
        Tracked arr[5];
        for (int i = 0; i < 5; ++i) {
            arr[i].id = i;
        }
        cout << "  数组构造完毕，共 5 个元素" << endl;
    }
    cout << "  离开作用域，析构上面 5 个元素" << endl;

    cout << "=== 动态对象数组：new Tracked[4] ===" << endl;
    Tracked* p = new Tracked[4];
    for (int i = 0; i < 4; ++i) {
        p[i].id = 10 + i;
    }
    cout << "  new Tracked[4] 构造完毕" << endl;
    delete[] p;
    cout << "  delete[] 完成，析构上面 4 个元素" << endl;

    cout << "结论：析构次数 = 元素个数，局部数组 5 次 + 动态数组 4 次 = 9 次" << endl;
    return 0;
}

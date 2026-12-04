// 基础题 3：范围 for 遍历 vector<int> 并把每个元素乘 2
#include <iostream>
#include <vector>
using namespace std;

void print(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); ++i) {
        cout << v[i] << (i + 1 == v.size() ? '\n' : ' ');
    }
}

int main() {
    vector<int> v = {1, 2, 3, 4, 5};
    cout << "原始元素：";
    print(v);

    // 关键：用引用 int&，否则 x 是元素的副本，乘 2 不会写回
    for (int& x : v) {
        x *= 2;
    }
    cout << "每个元素乘 2 后：";
    print(v);

    // 反例：值传递的 x 是副本，修改无效
    for (int x : v) {
        x *= 2;
    }
    cout << "用值传递再乘 2（无效）：";
    print(v);
    return 0;
}

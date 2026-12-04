// 基础题 1：声明 5x5 的二维 int 数组并初始化为单位矩阵
#include <iostream>
using namespace std;

int main() {
    // 直接使用初始化列表构造单位矩阵
    int m[5][5] = {
        {1, 0, 0, 0, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 0},
        {0, 0, 0, 0, 1}
    };

    cout << "5x5 单位矩阵（初始化列表）：" << endl;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            cout << m[i][j] << (j == 4 ? '\n' : ' ');
        }
    }

    // 另一种写法：先整体清零，再把主对角线置 1
    int n[5][5] = {};
    for (int i = 0; i < 5; ++i) {
        n[i][i] = 1;
    }

    int trace = 0;  // 单位矩阵的迹等于阶数 5
    for (int i = 0; i < 5; ++i) {
        trace += n[i][i];
    }
    cout << "循环方式生成后，主对角线元素之和（迹）= " << trace << endl;
    return 0;
}

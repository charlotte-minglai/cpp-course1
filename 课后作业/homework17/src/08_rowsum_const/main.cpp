// 挑战题 8：把例 6-2 的 rowSum 改造成 const 版本
#include <iostream>
using namespace std;

// 原版 rowSum 会把每行元素累加到 a[i][0]，属于写操作，因此不能加 const。
// const 版本改为通过输出数组 sums 返回结果，输入数组只读。
void rowSum(const int a[][4], int nRow, int sums[]) {
    for (int i = 0; i < nRow; ++i) {
        sums[i] = 0;
        for (int j = 0; j < 4; ++j) {
            sums[i] += a[i][j];
        }
    }
}

void printTable(const int a[][4], int nRow) {
    for (int i = 0; i < nRow; ++i) {
        cout << "  行 " << i << ": ";
        for (int j = 0; j < 4; ++j) {
            cout << a[i][j] << (j == 3 ? '\n' : ' ');
        }
    }
}

int main() {
    int table[3][4] = {
        {1, 2, 3, 4},
        {2, 3, 4, 5},
        {3, 4, 5, 6}
    };

    cout << "原始二维数组：" << endl;
    printTable(table, 3);

    int sums[3] = {0, 0, 0};
    rowSum(table, 3, sums);

    cout << "各行元素之和：" << endl;
    for (int i = 0; i < 3; ++i) {
        cout << "  第 " << i << " 行 sum = " << sums[i] << endl;
    }

    cout << "调用后原数组未被修改：" << endl;
    printTable(table, 3);
    return 0;
}

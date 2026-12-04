// 进阶题 4：int maxOf(const int a[], int n) 求数组最大值
#include <iostream>
#include <climits>
using namespace std;

// const 表示函数只读取数组元素，不会修改它们
int maxOf(const int a[], int n) {
    if (n <= 0) {
        return INT_MIN;  // 空数组约定返回 int 的最小值
    }
    int m = a[0];
    for (int i = 1; i < n; ++i) {
        if (a[i] > m) {
            m = a[i];
        }
    }
    return m;
}

int main() {
    int a[] = {17, -3, 42, 8, 42, 0, -25, 99, 5};
    const int n = static_cast<int>(sizeof(a) / sizeof(a[0]));
    cout << "数组元素：";
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i == n - 1 ? '\n' : ' ');
    }
    cout << "maxOf(a, " << n << ") = " << maxOf(a, n) << endl;

    // const 数组也可以传给 const int[] 形参，这正是加 const 的好处之一
    const int b[] = {3, 1, 4, 1, 5, 9, 2, 6};
    cout << "const 数组 b 的最大值 = " << maxOf(b, 8) << endl;

    cout << "空数组 maxOf(nullptr, 0) = " << maxOf(nullptr, 0)
         << "（即 INT_MIN）" << endl;
    return 0;
}

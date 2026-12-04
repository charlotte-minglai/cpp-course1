// 进阶题 5：用函数指针实现可切换升序/降序的 sort
#include <iostream>
using namespace std;

bool ascending(int a, int b) {
    return a < b;
}

bool descending(int a, int b) {
    return a > b;
}

// cmp 决定 a 是否应排在 b 前面
void sort(int* a, int n, bool (*cmp)(int, int)) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            if (!cmp(a[j], a[j + 1])) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
        }
    }
}

void print(const int* a, int n) {
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i == n - 1 ? '\n' : ' ');
    }
}

int main() {
    int a[] = {5, 2, 9, 1, 7, 3};
    const int n = static_cast<int>(sizeof(a) / sizeof(a[0]));

    cout << "原始数组：";
    print(a, n);

    sort(a, n, ascending);
    cout << "升序排序：";
    print(a, n);

    sort(a, n, descending);
    cout << "降序排序：";
    print(a, n);

    return 0;
}

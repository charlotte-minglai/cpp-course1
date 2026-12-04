// 基础题 1：运行时读入 n，创建 n 个 double 的动态数组并释放
#include <iostream>
using namespace std;

int main() {
    int n = 0;
    cout << "请输入元素个数 n：";
    if (!(cin >> n) || n <= 0) {
        cout << "输入无效，程序结束" << endl;
        return 1;
    }

    double* a = new double[n];  // 若需要零初始化，可写 new double[n]()
    cout << "请输入 " << n << " 个 double：";
    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        sum += a[i];
    }

    cout << "元素为：";
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i == n - 1 ? '\n' : ' ');
    }
    cout << "和 = " << sum << "，平均值 = " << sum / n << endl;

    delete[] a;   // 必须与 new[] 配对
    a = nullptr;  // 及时置空，避免悬空指针
    cout << "已执行 delete[] a 并将 a 置为 nullptr" << endl;
    return 0;
}

// 挑战题 7：最小二乘直线拟合 y = a + b*x 的公式验证
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    const int n = 5;
    double x[n] = {1.0, 2.0, 3.0, 4.0, 5.0};
    double y[n] = {2.1, 3.9, 6.2, 7.8, 10.1};

    double sx = 0.0, sy = 0.0, sxx = 0.0, sxy = 0.0;
    for (int i = 0; i < n; ++i) {
        sx += x[i];
        sy += y[i];
        sxx += x[i] * x[i];
        sxy += x[i] * y[i];
    }

    // 公式形式：Lxx = sum(xi^2) - (sum xi)^2 / n
    //           Lxy = sum(xi*yi) - (sum xi)(sum yi) / n
    double Lxx = sxx - sx * sx / n;
    double Lxy = sxy - sx * sy / n;
    double b = Lxy / Lxx;
    double a = (sy - b * sx) / n;

    cout << fixed << setprecision(4);
    cout << "sum x  = " << sx << endl;
    cout << "sum y  = " << sy << endl;
    cout << "sum x^2= " << sxx << endl;
    cout << "sum xy = " << sxy << endl;
    cout << "Lxx = " << Lxx << endl;
    cout << "Lxy = " << Lxy << endl;
    cout << "b = Lxy / Lxx = " << b << endl;
    cout << "a = (sum y - b*sum x)/n = " << a << endl;
    cout << "拟合直线：y = " << a << " + " << b << " * x" << endl;

    // 用离差形式再算一遍，验证两种写法等价
    double mx = sx / n;
    double my = sy / n;
    double Lxx2 = 0.0, Lxy2 = 0.0;
    for (int i = 0; i < n; ++i) {
        Lxx2 += (x[i] - mx) * (x[i] - mx);
        Lxy2 += (x[i] - mx) * (y[i] - my);
    }
    cout << "离差形式 Lxx = " << Lxx2 << "，Lxy = " << Lxy2 << endl;
    cout << "预测值：";
    for (int i = 0; i < n; ++i) {
        cout << a + b * x[i] << (i == n - 1 ? '\n' : ' ');
    }
    return 0;
}

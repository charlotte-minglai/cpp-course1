// 例8-7：变步长梯形积分法——类实现文件
#include "Trapzint.h"

#include <cmath>

// 被积函数 f(x) = ln(1 + x) / (1 + x^2)
double MyFunction::operator()(double x) const
{
    return std::log(1.0 + x) / (1.0 + x * x);
}

// 积分运算过程，重载为运算符 ()
double Trapz::operator()(double a, double b, double eps) const
{
    bool done = false;         // 精度是否已经满足
    int n = 1;                 // 当前区间的等分数
    double h = b - a;          // 当前步长
    double tn = h * (f(a) + f(b)) / 2.0; // n = 1 时的梯形积分值
    double t2n = tn;

    do
    {
        double sum = 0.0;
        // 新增的 n 个分点：a + (k + 0.5)h
        for (int k = 0; k < n; ++k)
        {
            double x = a + (k + 0.5) * h;
            sum += f(x);
        }
        t2n = (tn + h * sum) / 2.0; // 变步长梯形递推公式
        if (std::fabs(t2n - tn) < eps)
            done = true;            // 前后两次结果足够接近，停止细分
        else
        {
            tn = t2n;               // 为下一次细分做准备
            n *= 2;
            h /= 2.0;
        }
    } while (!done);

    return t2n;
}

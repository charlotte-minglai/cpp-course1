// 例8-7：变步长梯形积分法——主函数文件（课件中名为 intmain.cpp）
#include "Trapzint.h"

#include <iomanip>
#include <iostream>
using namespace std;

int main()
{
    MyFunction f;      // 具体被积函数对象
    Trapz trapz(f);    // 积分类对象，内部以 Function& 引用 f

    // 计算并输出积分结果，误差 eps = 1e-7
    cout << "TRAPZ Int: " << setprecision(7) << trapz(0, 2, 1e-7) << endl;
    return 0;
}

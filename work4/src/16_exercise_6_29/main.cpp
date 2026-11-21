// 编程练习 6-29：运行下列程序，观察执行结果，指出该程序是如何通过指针
// 造成安全性问题的，思考如何避免这个问题的发生。
#include <iostream>
using namespace std;

int main()
{
    int arr[] = {1, 2, 3};

    // reinterpret_cast 只是重新解释地址，不做任何类型检查：
    // p 把 arr[0] 的地址当成 double 对象的地址
    double *p = reinterpret_cast<double *>(&arr[0]);

    *p = 5; // 向 p 指向的位置写入 8 字节的 double，越过了 arr[0] 的边界

    cout << arr[0] << " " << arr[1] << " " << arr[2] << endl;
    return 0;
}

// 基础题 3：a[i] 的三种等价写法
#include <iostream>
using namespace std;

int main() {
    int a[5] = {10, 20, 30, 40, 50};
    int* p = a;  // p 指向 a[0]

    cout << "i  a[i]  *(a+i)  i[a]  *(p+i)" << endl;
    for (int i = 0; i < 5; ++i) {
        cout << i << "  " << a[i] << "  " << *(a + i) << "  " << i[a]
             << "  " << *(p + i) << endl;
    }

    cout << "第 2 个元素：a[2]=" << a[2] << "，*(a+2)=" << *(a + 2)
         << "，2[a]=" << 2[a] << "，*(p+2)=" << *(p + 2) << endl;
    return 0;
}

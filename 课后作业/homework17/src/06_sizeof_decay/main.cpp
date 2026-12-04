// 进阶题 6：sizeof 形参为何"失真"
#include <iostream>
using namespace std;

// 形参写成 const int a[] 时，编译器会把它调整（退化）为 const int*，
// 所以这里直接写指针类型，二者是等价的；sizeof 得到的是指针大小。
void showParam(const int* a) {
    cout << "  函数内 sizeof(a) = " << sizeof(a) << " 字节（指针大小）" << endl;
}

// 数组引用形参保留数组类型，sizeof 得到整个数组的字节数
void showRef(const int (&a)[10]) {
    cout << "  引用形参 sizeof(a) = " << sizeof(a) << " 字节（整个数组）" << endl;
}

int main() {
    int a[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int b[100] = {};

    cout << "main 中 sizeof(a) = " << sizeof(a) << " 字节，元素个数 = "
         << sizeof(a) / sizeof(a[0]) << endl;
    cout << "main 中 sizeof(b) = " << sizeof(b) << " 字节，元素个数 = "
         << sizeof(b) / sizeof(b[0]) << endl;

    cout << "把 a 传给 const int[] 形参：" << endl;
    showParam(a);
    cout << "把 b 传给 const int[] 形参：" << endl;
    showParam(b);

    cout << "把 a 传给数组引用形参：" << endl;
    showRef(a);
    return 0;
}

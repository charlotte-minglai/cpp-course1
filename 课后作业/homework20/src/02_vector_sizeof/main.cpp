// 基础题 2：arr.size() 与 sizeof(arr)/sizeof(arr[0]) 对 vector 为何不等
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> arr(10, 1);

    cout << "arr.size() = " << arr.size() << "（实际元素个数）" << endl;
    cout << "sizeof(arr) = " << sizeof(arr) << " 字节（vector 对象本身）" << endl;
    cout << "sizeof(arr[0]) = " << sizeof(arr[0]) << " 字节" << endl;
    cout << "sizeof(arr)/sizeof(arr[0]) = " << sizeof(arr) / sizeof(arr[0])
         << "（不是元素个数）" << endl;

    int raw[10] = {};
    cout << "对照普通数组：sizeof(raw)/sizeof(raw[0]) = "
         << sizeof(raw) / sizeof(raw[0]) << "（确实是元素个数）" << endl;

    cout << "vector 的元素存放在堆上，对象内部通常只有三个指针："
         << "起始地址、结束地址、容量末尾" << endl;
    return 0;
}

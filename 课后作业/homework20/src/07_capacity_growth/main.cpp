// 挑战题 7：观察 vector 的 push_back 与 capacity 扩容机制
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v;
    size_t oldCap = v.capacity();
    cout << "初始 size = " << v.size() << "，capacity = " << oldCap << endl;

    for (int i = 1; i <= 100; ++i) {
        v.push_back(i);
        if (v.capacity() != oldCap) {
            oldCap = v.capacity();
            cout << "push_back(" << i << ") 后：size = " << v.size()
                 << "，capacity = " << v.capacity() << endl;
        }
    }

    cout << "最终 size = " << v.size() << "，capacity = " << v.capacity() << endl;
    cout << "扩容时旧元素被搬到新内存，所有迭代器/引用/指针都会失效" << endl;

    v.reserve(256);
    cout << "reserve(256) 后 capacity = " << v.capacity() << endl;
    return 0;
}

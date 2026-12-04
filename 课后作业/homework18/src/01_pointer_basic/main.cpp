// 基础题 1：通过指针间接修改 i 的值
#include <iostream>
using namespace std;

int main() {
    int i = 3;
    int* p = &i;

    cout << "初始状态：" << endl;
    cout << "  i = " << i << endl;
    cout << "  p == &i ? " << (p == &i ? "是" : "否") << endl;
    cout << "  *p = " << *p << endl;
    cout << "  p 保存的地址 = " << static_cast<void*>(p) << endl;

    *p = 5;  // 解引用 p，把 5 写入 p 所指向的对象 i

    cout << "执行 *p = 5 之后：" << endl;
    cout << "  i = " << i << "  （i 被间接修改）" << endl;
    cout << "  *p = " << *p << endl;
    cout << "  p 保存的地址不变 = " << static_cast<void*>(p) << endl;
    return 0;
}

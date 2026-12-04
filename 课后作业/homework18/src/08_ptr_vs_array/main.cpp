// 挑战题 8：char *c[4] 与 char (*c)[4] 的内存差异
#include <iostream>
using namespace std;

int main() {
    char* c[4];    // 数组，含 4 个 char* 元素
    char (*d)[4];  // 指针，指向一个 char[4] 数组

    cout << "sizeof(char*[4])      = " << sizeof(c) << " 字节（数组本身）" << endl;
    cout << "sizeof(char(*)[4])    = " << sizeof(d) << " 字节（一个指针）" << endl;
    cout << "sizeof(*d)            = " << sizeof(*d) << " 字节（它指向的 char[4]）" << endl;
    cout << "sizeof(c[0])          = " << sizeof(c[0]) << " 字节（一个 char*）" << endl;
    cout << "sizeof(c)/sizeof(c[0]) = "
         << sizeof(c) / sizeof(c[0]) << " 个元素" << endl;

    char line[4] = {'C', '+', '+', '\0'};
    d = &line;    // d 指向整个 char[4]
    c[0] = line;  // c[0] 指向 line 的首字符

    cout << "d 指向的字符串：" << *d << endl;
    cout << "c[0] 指向的字符串：" << c[0] << endl;
    cout << "两者首地址相同：" << (static_cast<void*>(*d) == static_cast<void*>(c[0]) ? "是" : "否")
         << endl;

    // c[1] ~ c[3] 未初始化，这里不解引用它们
    return 0;
}

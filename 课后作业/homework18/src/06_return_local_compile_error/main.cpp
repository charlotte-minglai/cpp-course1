// 进阶题 6：返回局部变量地址（危险示例，单独隔离，不参与统一编译）
#include <iostream>
using namespace std;

int* makeLocal() {
    int x = 42;
    return &x;  // GCC 会给出 -Wreturn-local-addr 警告，运行时是未定义行为
}

int main() {
    int* p = makeLocal();
    cout << "函数返回后读取悬空指针：" << *p << endl;
    return 0;
}

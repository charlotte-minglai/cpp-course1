// 修正后的程序：与 02_debug_broken_compile_error 对照。
#include <iostream>
using namespace std;

int add(int a, int b) {
    return a + b;
}

int main() {
    int x = 3;
    int y = 5;
    int sum = add(x, y);
    cout << "sum = " << sum << endl;
    return 0;
}

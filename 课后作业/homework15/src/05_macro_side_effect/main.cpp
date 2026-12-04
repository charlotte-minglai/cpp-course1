// 分析 MAX(a++, b++) 的执行结果：宏参数被多次求值导致自增次数异常。
#include <iostream>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int safeMax(int a, int b) {
    return a > b ? a : b;
}

int main() {
    int a = 1;
    int b = 2;
    int m = MAX(a++, b++);
    std::cout << "宏版本 MAX(a++, b++):  m=" << m
              << "，a=" << a << "，b=" << b << '\n';

    a = 1;
    b = 2;
    int n = safeMax(a++, b++);
    std::cout << "函数版本 safeMax(a++, b++): n=" << n
              << "，a=" << a << "，b=" << b << '\n';

    double x = 2.5;
    double y = 3.5;
    std::cout << "宏也接受 double: MAX(2.5, 3.5) = " << MAX(x, y) << '\n';

    int i = 2;
    int array[3] = {10, 20, 30};
    int wrong = MAX(i++, 1);          // 条件为真，i++ 被求值，i 再加一次
    std::cout << "MAX(i++, 1) = " << wrong << "，i=" << i
              << "，array[0]=" << array[0] << '\n';
    return 0;
}

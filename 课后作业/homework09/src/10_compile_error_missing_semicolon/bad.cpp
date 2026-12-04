// 故意缺少分号，用于演示编译错误。不要参与正常编译。
#include <iostream>

int main() {
    int x = 1
    std::cout << x << std::endl;
    return 0;
}

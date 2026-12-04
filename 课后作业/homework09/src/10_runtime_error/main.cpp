// 运行期错误：编译、链接都通过，运行到某条语句才失败
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    std::vector<int> v{10, 20, 30};

    std::cout << "程序已成功编译并链接，开始运行。\n";

    try {
        // at() 会做下标检查，越界时抛出 std::out_of_range
        int value = v.at(5);
        std::cout << "v.at(5) = " << value << "\n";
    } catch (const std::out_of_range& e) {
        std::cout << "捕获运行期错误：std::out_of_range: " << e.what() << "\n";
    }

    std::cout << "若改成整数除以 0 或解引用空指针，则属于未定义行为，"
                 "可能直接崩溃，本程序不做这种危险演示。\n";
    std::cout << "程序正常收尾。\n";
    return 0;
}

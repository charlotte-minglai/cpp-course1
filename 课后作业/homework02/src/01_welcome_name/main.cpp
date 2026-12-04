// 输入姓名，输出欢迎语。使用 getline 读取整行，允许姓名中包含空格。
#include <iostream>
#include <string>

int main() {
    std::string name;

    std::cout << "请输入你的姓名：";
    if (!std::getline(std::cin, name)) {
        std::cout << "没有读到姓名，程序结束。\n";
        return 1;
    }

    if (name.empty()) {
        name = "同学";
    }

    std::cout << "你好，" << name << "！欢迎来到 C++ 的世界。\n";
    std::cout << "你的姓名长度是 " << name.size() << " 个字节。\n";
    return 0;
}

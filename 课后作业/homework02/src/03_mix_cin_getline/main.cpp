// 演示 cin >> 与 getline 混用时的“残留换行”问题，并给出正确写法。
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

int main() {
    // 一、用 stringstream 复现错误：>> 读完后，缓冲区里留下 '\n'
    {
        std::istringstream in("42\nAlice Wang\n");
        int age = 0;
        std::string name;
        in >> age;
        std::getline(in, name);  // 读到的是空行
        std::cout << "[错误示范] age = " << age
                  << ", getline 得到的 name 为空: "
                  << (name.empty() ? "yes" : "no") << '\n';
    }

    // 二、用 stringstream 演示正确写法：getline 前先 ignore 掉换行
    {
        std::istringstream in("42\nAlice Wang\n");
        int age = 0;
        std::string name;
        in >> age;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(in, name);
        std::cout << "[正确示范] age = " << age << ", name = " << name << '\n';
    }

    // 三、在真实标准输入上按正确顺序读取
    int age = 0;
    std::string name;
    std::cout << "请输入年龄：";
    if (!(std::cin >> age)) {
        std::cout << "年龄输入错误。\n";
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "请输入姓名：";
    if (!std::getline(std::cin, name)) {
        std::cout << "姓名读取失败。\n";
        return 1;
    }
    std::cout << "你好，" << name << "，你今年 " << age << " 岁。\n";
    return 0;
}

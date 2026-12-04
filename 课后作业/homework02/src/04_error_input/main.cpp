// 错误输入时给出优雅提示：清空错误状态、丢弃本行剩余字符、重新读取。
#include <iostream>
#include <limits>

int main() {
    int age = -1;

    while (true) {
        std::cout << "请输入 0 到 150 之间的年龄：";
        if (std::cin >> age) {
            if (age >= 0 && age <= 150) {
                break;
            }
            std::cout << "数值 " << age << " 超出范围，请重新输入。\n";
        } else {
            std::cout << "这不是一个整数，请重新输入。\n";
            std::cin.clear();  // 清除 failbit
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (std::cin.eof()) {
            std::cout << "输入已结束，程序退出。\n";
            return 1;
        }
    }

    std::cout << "输入有效，年龄 = " << age << "。\n";
    return 0;
}

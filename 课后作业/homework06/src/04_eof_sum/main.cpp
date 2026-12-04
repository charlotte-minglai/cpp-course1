// 基础题 4：用 while 读 EOF 求和
// 从标准输入连续读整数，直到文件结束（Windows 控制台按 Ctrl+Z 回车，管道输入自然 EOF）。
#include <iostream>

int main() {
    long long sum = 0;
    int count = 0;
    int value = 0;

    std::cout << "请输入若干个整数（空格或换行分隔），输入结束后统计：\n";
    while (std::cin >> value) {  // 读取失败（遇到 EOF 或非数字）即退出
        sum += value;
        ++count;
    }

    if (count == 0) {
        std::cout << "没有读到任何整数。\n";
        return 0;
    }
    std::cout << "共 " << count << " 个数，总和 = " << sum
              << "，平均值 = " << static_cast<double>(sum) / count << '\n';
    return 0;
}

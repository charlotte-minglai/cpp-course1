// 读入 3 个整数，输出平均数。同时对比整数除法和浮点除法。
#include <iomanip>
#include <iostream>

int main() {
    int a = 0, b = 0, c = 0;

    std::cout << "请输入三个整数（用空格分隔）：";
    if (!(std::cin >> a >> b >> c)) {
        std::cout << "输入格式错误：需要三个整数。\n";
        return 1;
    }

    int integer_average = (a + b + c) / 3;
    double real_average = (a + b + c) / 3.0;

    std::cout << "你输入的是：" << a << " " << b << " " << c << '\n';
    std::cout << "整数除法结果：(a + b + c) / 3 = " << integer_average << '\n';
    std::cout << "浮点平均数（保留 2 位小数）：" << std::fixed
              << std::setprecision(2) << real_average << '\n';
    return 0;
}

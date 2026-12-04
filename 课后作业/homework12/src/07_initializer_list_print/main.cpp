// 用 std::initializer_list 写 print_func
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <string>

template <typename T>
void printFunc(const std::string& label, std::initializer_list<T> values) {
    std::cout << label << "（" << values.size() << " 个）：";
    for (const auto& value : values) {
        std::cout << value << " ";
    }
    std::cout << "\n";
}

template <typename T>
T sumOf(std::initializer_list<T> values) {
    return std::accumulate(values.begin(), values.end(), T{});
}

int main() {
    printFunc("整数", {1, 2, 3, 4, 5});
    printFunc("小数", {1.5, 2.5, 3.5});
    printFunc<std::string>("字符串", {"珞珈", "东湖", "樱花"});

    std::cout << "整数和 = " << sumOf({1, 2, 3, 4, 5}) << "\n";
    std::cout << "小数和 = " << sumOf({1.5, 2.5, 3.5}) << "\n";

    std::cout << "initializer_list 只保存元素的只读视图，不拥有元素；"
                 "常用于固定个数的初始化参数。\n";
    return 0;
}

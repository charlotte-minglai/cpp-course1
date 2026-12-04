// L1 类型辨识 + 简单表达式：5 道读程序题的实际运行结果，
// 以及 3 段声明的编译/使用验证。
#include <iostream>

namespace {
double add(int a, int b) {
    return a + b;
}
}  // namespace

int main() {
    std::cout << "== read-program results ==\n";

    // Q1：负数的整数除法与取模
    {
        int a = -7;
        int b = 3;
        std::cout << "Q1: " << a / b << ' ' << a % b << '\n';
    }

    // Q2：char 与 int 的相互转换
    {
        char c = 'A';
        int n = c + 1;
        std::cout << "Q2: " << n << ' ' << static_cast<char>(n) << '\n';
    }

    // Q3：无符号整数下溢
    {
        unsigned int u = 0;
        u -= 1;
        std::cout << "Q3: " << u << '\n';
    }

    // Q4：后置自增与前置自增分开写，避免未定义行为
    {
        int x = 5;
        int y = x++;
        int z = ++x;
        std::cout << "Q4: " << x << ' ' << y << ' ' << z << '\n';
    }

    // Q5：sizeof 数组与 sizeof 元素
    {
        int arr[5] = {10, 20, 30, 40, 50};
        std::cout << "Q5: " << sizeof(arr) << ' ' << sizeof(arr[0]) << ' '
                  << sizeof(arr) / sizeof(arr[0]) << '\n';
    }

    // 3 段声明：指向常量的指针、常量指针、函数指针
    std::cout << "== declarations ==\n";
    int value = 10;
    const int* p1 = &value;          // 指向 const int 的指针
    int* const p2 = &value;          // const 指针，指向 int
    double (*p3)(int, int) = &add;   // 指向函数的指针

    std::cout << "p1 = " << *p1 << ", p2 = " << *p2
              << ", p3(3, 4) = " << p3(3, 4) << '\n';
    return 0;
}

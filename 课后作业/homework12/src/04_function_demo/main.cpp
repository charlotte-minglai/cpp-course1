// 函数基础综合 demo：原型、重载、默认参数、值/引用传递
#include <iostream>
#include <string>

// 函数原型：让 main 在定义之前就能调用
int add(int a, int b);
double add(double a, double b);
int add(int a, int b, int c);
int power(int base, int exponent = 2);          // 默认参数
void repeat(const std::string& text, int times = 2);
void addOne(int x);                              // 值传递
void addOneRef(int& x);                          // 引用传递

int main() {
    std::cout << "重载：add(2, 3) = " << add(2, 3) << "\n";
    std::cout << "重载：add(2.5, 3.5) = " << add(2.5, 3.5) << "\n";
    std::cout << "重载：add(1, 2, 3) = " << add(1, 2, 3) << "\n";

    std::cout << "默认参数：power(5) = " << power(5)
              << "，power(2, 10) = " << power(2, 10) << "\n";

    std::cout << "默认参数 repeat(\"Hi\")：";
    repeat("Hi");
    std::cout << "显式参数 repeat(\"Go\", 3)：";
    repeat("Go", 3);

    int v = 10;
    addOne(v);
    std::cout << "值传递后 v = " << v << "（函数改的是副本）\n";
    addOneRef(v);
    std::cout << "引用传递后 v = " << v << "（函数改的是原变量）\n";
    return 0;
}

int add(int a, int b) { return a + b; }
double add(double a, double b) { return a + b; }
int add(int a, int b, int c) { return a + b + c; }

int power(int base, int exponent) {
    int result = 1;
    for (int i = 0; i < exponent; ++i) result *= base;
    return result;
}

void repeat(const std::string& text, int times) {
    for (int i = 0; i < times; ++i) std::cout << text << " ";
    std::cout << "\n";
}

void addOne(int x) { ++x; }
void addOneRef(int& x) { ++x; }

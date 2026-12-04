// 进阶题 3：用 -O0 vs -O2 看汇编
// 本程序本身只输出结果；汇编对比在 README 中，用
//   g++ -O0 -S main.cpp -o main_O0.s
//   g++ -O2 -S main.cpp -o main_O2.s
// 生成后对比 add / sum_to 两个函数。
#include <iostream>

// 简单函数：-O2 下通常只剩 lea / add 两条指令
int add(int a, int b) {
    return a + b;
}

// 循环求和：-O2 可能把它优化成等差数列公式
int sum_to(int n) {
    int sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += i;
    }
    return sum;
}

int main() {
    volatile int a = 17;
    volatile int b = 25;
    std::cout << "add(17, 25) = " << add(a, b) << '\n';
    std::cout << "sum_to(100) = " << sum_to(100) << '\n';
    return 0;
}

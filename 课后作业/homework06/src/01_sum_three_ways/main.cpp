// 基础题 1：求 1+2+...+n 的三种写法（for / while / 递归），外加公式法对照
#include <iostream>

// 写法一：for 循环
long long sum_for(int n) {
    long long s = 0;
    for (int i = 1; i <= n; ++i) {
        s += i;
    }
    return s;
}

// 写法二：while 循环
long long sum_while(int n) {
    long long s = 0;
    int i = 1;
    while (i <= n) {
        s += i;
        ++i;
    }
    return s;
}

// 写法三：递归
long long sum_recursive(int n) {
    if (n <= 0) {
        return 0;
    }
    return n + sum_recursive(n - 1);
}

// 附加：等差数列公式
long long sum_formula(int n) {
    return static_cast<long long>(n) * (n + 1) / 2;
}

int main() {
    for (int n : {1, 10, 100, 1000}) {
        long long a = sum_for(n);
        long long b = sum_while(n);
        long long c = sum_recursive(n);
        long long d = sum_formula(n);
        std::cout << "n = " << n << "：for = " << a << "，while = " << b
                  << "，递归 = " << c << "，公式 = " << d << '\n';
        if (a == b && b == c && c == d) {
            std::cout << "  四种结果一致\n";
        } else {
            std::cout << "  结果不一致，请检查！\n";
        }
    }
    return 0;
}

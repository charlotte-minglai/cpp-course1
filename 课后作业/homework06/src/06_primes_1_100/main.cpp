// 进阶题 2：打印 1~100 内的素数
#include <iostream>

bool is_prime(int n) {
    if (n < 2) {
        return false;
    }
    for (int d = 2; d * d <= n; ++d) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int count = 0;
    long long sum = 0;
    std::cout << "1~100 内的素数：\n";
    for (int n = 1; n <= 100; ++n) {
        if (is_prime(n)) {
            std::cout << n << ' ';
            ++count;
            sum += n;
        }
    }
    std::cout << "\n\n共 " << count << " 个，总和 = " << sum << '\n';

    std::cout << "孪生素数对（相差 2）：";
    for (int n = 3; n <= 100; ++n) {
        if (is_prime(n) && is_prime(n + 2)) {
            std::cout << '(' << n << ',' << n + 2 << ") ";
        }
    }
    std::cout << '\n';
    return 0;
}

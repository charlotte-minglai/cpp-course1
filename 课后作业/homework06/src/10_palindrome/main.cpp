// 挑战题 2：回文数判定（整数反转法与字符串法）
#include <climits>
#include <iostream>
#include <string>

// 方法一：反转整数后与原数比较。用 long long 避免反转过程溢出。
bool is_palindrome_number(long long n) {
    if (n < 0) {
        return false;  // 负数带负号，不视为回文数
    }
    long long original = n;
    long long reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return reversed == original;
}

// 方法二：转成字符串，双指针向中间比较
bool is_palindrome_string(long long n) {
    if (n < 0) {
        return false;
    }
    std::string s = std::to_string(n);
    std::size_t i = 0;
    std::size_t j = s.size() - 1;
    while (i < j) {
        if (s[i] != s[j]) {
            return false;
        }
        ++i;
        --j;
    }
    return true;
}

int main() {
    long long cases[] = {0, 7, 121, 12321, 1001, 1234, 123321, 2147447412LL, -121};
    std::cout << "数值        整数反转法  字符串法\n";
    for (long long n : cases) {
        std::cout << n << "    " << (is_palindrome_number(n) ? "是" : "否")
                  << "        " << (is_palindrome_string(n) ? "是" : "否") << '\n';
    }
    std::cout << "int 最大值 " << INT_MAX << " 反转后会超出 int，"
              << "所以反转过程用 long long。\n";
    return 0;
}

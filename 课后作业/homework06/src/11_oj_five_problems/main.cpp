// 挑战题 3：OJ 入门 5 道题实战
// 把五道入门题写成函数，用固定样例输入依次求解并打印，方便对照 OJ 的输入输出格式。
//   1) A+B Problem：读两个整数，输出和
//   2) 奇偶判断：读一个整数，输出 奇数/偶数
//   3) 三数最大值：读三个整数，输出最大值
//   4) 1..n 求和：读 n，输出 1+2+...+n
//   5) 数字反转：读一个非负整数，输出去掉前导零后的反转结果
#include <iostream>
#include <sstream>
#include <string>

int solve_a_plus_b(const std::string& line) {
    std::istringstream in(line);
    int a = 0, b = 0;
    in >> a >> b;
    return a + b;
}

std::string solve_parity(const std::string& line) {
    std::istringstream in(line);
    int n = 0;
    in >> n;
    return (n % 2 == 0) ? "偶数" : "奇数";
}

int solve_max3(const std::string& line) {
    std::istringstream in(line);
    int a = 0, b = 0, c = 0;
    in >> a >> b >> c;
    int m = a > b ? a : b;
    return m > c ? m : c;
}

long long solve_sum(const std::string& line) {
    std::istringstream in(line);
    long long n = 0;
    in >> n;
    return n * (n + 1) / 2;
}

long long solve_reverse(const std::string& line) {
    std::istringstream in(line);
    long long n = 0;
    in >> n;
    long long r = 0;
    while (n > 0) {
        r = r * 10 + n % 10;
        n /= 10;
    }
    return r;
}

int main() {
    std::cout << "OJ 入门 5 题（固定样例）：\n";
    std::cout << "1) A+B           输入 [3 5]       输出 " << solve_a_plus_b("3 5") << '\n';
    std::cout << "2) 奇偶判断      输入 [7]         输出 " << solve_parity("7") << '\n';
    std::cout << "3) 三数最大值    输入 [12 45 23]  输出 " << solve_max3("12 45 23") << '\n';
    std::cout << "4) 1..n 求和     输入 [100]       输出 " << solve_sum("100") << '\n';
    std::cout << "5) 数字反转      输入 [12300]     输出 " << solve_reverse("12300") << '\n';

    std::cout << "\n边界样例：\n";
    std::cout << "A+B [-5 5] = " << solve_a_plus_b("-5 5") << '\n';
    std::cout << "奇偶 [0] = " << solve_parity("0") << '\n';
    std::cout << "三数最大值 [-3 -9 -1] = " << solve_max3("-3 -9 -1") << '\n';
    std::cout << "求和 [1] = " << solve_sum("1") << '\n';
    std::cout << "数字反转 [0] = " << solve_reverse("0")
              << "，[1000000000] = " << solve_reverse("1000000000") << '\n';
    return 0;
}

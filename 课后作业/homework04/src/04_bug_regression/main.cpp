// L2 回归测试：先用 AI 找出“整数求平均”的 bug，再用测试用例锁住修复。
#include <cmath>
#include <iomanip>
#include <iostream>

// 有 bug 的版本：两个 int 相加后做整数除法
int average_buggy(int a, int b) {
    return (a + b) / 2;
}

// 修复版：参数和运算都提升为 double
double average_fixed(double a, double b) {
    return (a + b) / 2.0;
}

struct TestCase {
    int a;
    int b;
    double expected;
    const char* note;
};

int main() {
    const TestCase tests[] = {
        {3, 4, 3.5, "odd sum"},
        {1, 2, 1.5, "odd sum"},
        {-3, 4, 0.5, "negative operand"},
        {5, 6, 5.5, "odd sum"},
    };

    std::cout << "AI diagnosis:\n";
    std::cout << "  1) (a + b) / 2 uses integer division, odd sums are truncated.\n";
    std::cout << "  2) a + b may overflow int when both inputs are large.\n";
    std::cout << "Regression tests:\n";

    int buggy_pass = 0;
    int fixed_pass = 0;
    std::cout << std::fixed << std::setprecision(2);

    for (const TestCase& t : tests) {
        const double buggy = average_buggy(t.a, t.b);
        const double fixed = average_fixed(t.a, t.b);
        const bool buggy_ok = std::fabs(buggy - t.expected) < 1e-9;
        const bool fixed_ok = std::fabs(fixed - t.expected) < 1e-9;
        if (buggy_ok) ++buggy_pass;
        if (fixed_ok) ++fixed_pass;

        std::cout << "  avg(" << t.a << ", " << t.b << ") expected "
                  << t.expected << " | buggy = " << buggy
                  << (buggy_ok ? " [PASS]" : " [FAIL]")
                  << " | fixed = " << fixed
                  << (fixed_ok ? " [PASS]" : " [FAIL]")
                  << "  (" << t.note << ")\n";
    }

    std::cout << "summary: buggy " << buggy_pass << "/4 passed, fixed "
              << fixed_pass << "/4 passed\n";
    std::cout << "verdict: regression tests catch the integer-division bug; "
                 "the fixed version passes all cases.\n";
    return 0;
}

// 递归 Fibonacci + 记忆化：对比调用次数
#include <iostream>
#include <vector>

class FibSolver {
public:
    explicit FibSolver(int n) : memo_(n + 1, 0), calls_(0) {}

    unsigned long long solve(int n) {
        ++calls_;
        if (n < 2) return static_cast<unsigned long long>(n);
        if (memo_[n] != 0) return memo_[n];
        memo_[n] = solve(n - 1) + solve(n - 2);
        return memo_[n];
    }

    unsigned long long calls() const { return calls_; }

private:
    std::vector<unsigned long long> memo_;
    unsigned long long calls_;
};

unsigned long long naiveFib(int n, unsigned long long& calls) {
    ++calls;
    if (n < 2) return static_cast<unsigned long long>(n);
    return naiveFib(n - 1, calls) + naiveFib(n - 2, calls);
}

int main() {
    const int n = 35;

    unsigned long long naiveCalls = 0;
    unsigned long long naiveResult = naiveFib(n, naiveCalls);
    std::cout << "朴素递归 fib(" << n << ") = " << naiveResult
              << "，调用次数 = " << naiveCalls << "\n";

    FibSolver solver(n);
    unsigned long long memoResult = solver.solve(n);
    std::cout << "记忆化递归 fib(" << n << ") = " << memoResult
              << "，调用次数 = " << solver.calls() << "\n";

    FibSolver big(50);
    std::cout << "记忆化 fib(50) = " << big.solve(50)
              << "，调用次数 = " << big.calls() << "\n";

    std::cout << "记忆化把指数级重复计算降为 O(n)；代价是需要 O(n) 的缓存空间。\n";
    return 0;
}

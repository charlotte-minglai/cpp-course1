// mutable：在 const 成员函数中修改“逻辑上不属于对象状态”的成员
#include <iostream>
#include <vector>

class PrimeChecker {
private:
    mutable std::vector<int> cache;  // 缓存：对外不可见，可被 const 函数修改
    mutable int computations;        // 统计真正执行过的计算次数
public:
    PrimeChecker() : computations(0) {}

    bool isPrime(int n) const {
        if (n < 2) return false;
        if (static_cast<int>(cache.size()) <= n) {
            cache.resize(n + 1, -1);  // -1 未知，0 合数，1 素数
        }
        if (cache[n] != -1) {
            std::cout << "  isPrime(" << n << ") 命中缓存\n";
            return cache[n] == 1;
        }

        ++computations;               // mutable 成员，const 函数里也能改
        bool prime = true;
        for (int d = 2; d * d <= n; ++d) {
            if (n % d == 0) { prime = false; break; }
        }
        cache[n] = prime ? 1 : 0;
        std::cout << "  isPrime(" << n << ") 首次计算\n";
        return prime;
    }

    int computationsCount() const { return computations; }
};

int main() {
    const PrimeChecker checker;       // 常对象：只能调用 const 成员函数
    int numbers[] = {97, 97, 100, 97, 101};

    for (int n : numbers) {
        bool prime = checker.isPrime(n);   // 先调用，避免与后续输出交错
        std::cout << n << " 是素数吗？" << (prime ? "是" : "否") << "\n";
    }

    std::cout << "实际计算次数 = " << checker.computationsCount()
              << "（5 次查询只算了 3 个不同的数）\n";
    std::cout << "对象对外仍是 const：balance 之类的逻辑状态没有被改变，"
                 "缓存只是实现细节。\n";
    return 0;
}

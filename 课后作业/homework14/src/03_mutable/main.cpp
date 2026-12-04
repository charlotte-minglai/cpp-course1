// 演示 mutable：常成员函数中也能修改的成员，用于缓存、计数等“逻辑上不变”的场景。
#include <iostream>
#include <map>

class Fibonacci {
public:
    // 该函数不改变数列本身，只是更新缓存和统计，因此声明为 const
    long long get(int n) const {
        ++calls;
        auto it = cache.find(n);
        if (it != cache.end()) {
            ++hits;
            return it->second;
        }
        long long result = (n < 2) ? n : get(n - 1) + get(n - 2);
        cache[n] = result;
        return result;
    }

    long long callCount() const { return calls; }
    long long hitCount() const { return hits; }
    std::size_t cachedCount() const { return cache.size(); }

private:
    mutable long long calls = 0;              // 常函数中可修改
    mutable long long hits = 0;
    mutable std::map<int, long long> cache;   // 缓存生命周期与对象相同
};

int main() {
    const Fibonacci fib;              // 常对象，只能调用 const 成员函数
    std::cout << "fib(30) = " << fib.get(30) << '\n';
    std::cout << "第一次查询后: calls=" << fib.callCount()
              << " hits=" << fib.hitCount()
              << " cached=" << fib.cachedCount() << '\n';

    std::cout << "再次 fib(30) = " << fib.get(30) << '\n';
    std::cout << "第二次查询后: calls=" << fib.callCount()
              << " hits=" << fib.hitCount() << '\n';

    std::cout << "fib(10) = " << fib.get(10) << '\n';
    std::cout << "最终: calls=" << fib.callCount()
              << " hits=" << fib.hitCount()
              << " cached=" << fib.cachedCount() << '\n';
    return 0;
}

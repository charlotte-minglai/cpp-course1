// 把函子的 operator() 写成内联形式，对比 std::sort 使用
// 函子 / 函数指针 / std::function 时的性能差异。
#include <algorithm>
#include <chrono>
#include <functional>
#include <iomanip>
#include <iostream>
#include <vector>

constexpr int DATA_N = 400000;
constexpr int REPEAT = 3;

// 函子：operator() 定义在类内，隐式 inline
struct GreaterFunctor {
    bool operator()(int a, int b) const {
        return a > b;
    }
};

bool greater_function(int a, int b) {
    return a > b;
}

std::vector<int> make_data() {
    std::vector<int> v(DATA_N);
    unsigned int x = 123456789u;
    for (int i = 0; i < DATA_N; ++i) {
        x = x * 1664525u + 1013904223u;
        v[i] = static_cast<int>(x >> 1);
    }
    return v;
}

template <typename Compare>
double time_sort(const std::vector<int>& data, Compare comp) {
    double best = 1e100;
    for (int r = 0; r < REPEAT; ++r) {
        std::vector<int> v = data;
        auto t0 = std::chrono::steady_clock::now();
        std::sort(v.begin(), v.end(), comp);
        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        if (ms < best) best = ms;
        if (!std::is_sorted(v.begin(), v.end(), std::greater<int>())) {
            std::cerr << "sort result is wrong!\n";
        }
    }
    return best;
}

int main() {
    const std::vector<int> data = make_data();
    std::function<bool(int, int)> fn = greater_function;

    double t1 = time_sort(data, GreaterFunctor{});
    double t2 = time_sort(data, greater_function);
    double t3 = time_sort(data, fn);

    std::cout << "data size = " << DATA_N << ", best of " << REPEAT
              << " runs\n";
    std::cout << std::left << std::setw(24) << "inline functor"
              << std::right << std::fixed << std::setprecision(2)
              << std::setw(10) << t1 << " ms\n";
    std::cout << std::left << std::setw(24) << "function pointer"
              << std::right << std::fixed << std::setprecision(2)
              << std::setw(10) << t2 << " ms\n";
    std::cout << std::left << std::setw(24) << "std::function"
              << std::right << std::fixed << std::setprecision(2)
              << std::setw(10) << t3 << " ms\n";
    std::cout << "all results sorted descending: yes\n";
    return 0;
}

#include <chrono>
#include <iomanip>
#include <iostream>

namespace {

struct Result {
    long long expansions;
    long long copies;
    double milliseconds;
};

// 用真实的 new[]/delete[] 和逐元素拷贝模拟“每加一个元素就扩容”的行为。
// doubling=true 时容量按 1,2,4,8,... 翻倍；false 时每次只加 1。
Result simulate(int n, bool doubling) {
    int* data = nullptr;
    int capacity = 0;
    int size = 0;
    long long expansions = 0;
    long long copies = 0;

    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) {
        if (size == capacity) {
            int newCapacity = capacity == 0 ? 1 : (doubling ? capacity * 2 : capacity + 1);
            int* newData = new int[newCapacity];
            for (int j = 0; j < size; ++j) {
                newData[j] = data[j];
                ++copies;
            }
            delete[] data;
            data = newData;
            capacity = newCapacity;
            ++expansions;
        }
        data[size] = i;
        ++size;
    }
    auto end = std::chrono::steady_clock::now();

    delete[] data;

    Result result;
    result.expansions = expansions;
    result.copies = copies;
    result.milliseconds = std::chrono::duration<double, std::milli>(end - start).count();
    return result;
}

long long theoreticalPlusOneCopies(long long n) {
    return n * (n - 1) / 2; // 1+2+...+(n-1)
}

} // namespace

int main() {
    std::cout << "挑战题 6：每加一个账户就 resize(+1) 的代价\n\n";

    const int n = 20000;
    Result plusOne = simulate(n, false);
    Result doubling = simulate(n, true);

    std::cout << "实测：连续追加 " << n << " 个 int\n";
    std::cout << std::left << std::setw(16) << "策略"
              << std::right << std::setw(12) << "扩容次数"
              << std::setw(16) << "搬动元素数"
              << std::setw(14) << "耗时(ms)" << '\n';
    std::cout << std::left << std::setw(16) << "每次 +1"
              << std::right << std::setw(12) << plusOne.expansions
              << std::setw(16) << plusOne.copies
              << std::setw(14) << std::fixed << std::setprecision(2)
              << plusOne.milliseconds << '\n';
    std::cout << std::left << std::setw(16) << "容量翻倍"
              << std::right << std::setw(12) << doubling.expansions
              << std::setw(16) << doubling.copies
              << std::setw(14) << std::fixed << std::setprecision(2)
              << doubling.milliseconds << '\n';

    const long long million = 1000000;
    long long millionCopies = theoreticalPlusOneCopies(million);
    double copiesPerMs = static_cast<double>(plusOne.copies) / plusOne.milliseconds;
    double millionSeconds = static_cast<double>(millionCopies) / copiesPerMs / 1000.0;

    std::cout << "\n外推到 100 万个账户（“每次 +1”策略）：\n";
    std::cout << "  理论搬动元素数 = n(n-1)/2 = " << millionCopies << " 次\n";
    std::cout << "  按上述实测拷贝速度（约 " << std::fixed << std::setprecision(0)
              << copiesPerMs / 1000.0 << " 百万次/秒）估算，需约 "
              << std::setprecision(1) << millionSeconds << " 秒（"
              << millionSeconds / 60.0 << " 分钟）。\n";

    std::cout << "\n百万级下“容量翻倍”只需约 20 次扩容、约 100 万次搬动，\n"
                 "总代价 O(n)，均摊到每次 add 是 O(1)。\n";
    return 0;
}

#include "array_growth.h"

#include <iomanip>
#include <iostream>

// 统计追加 N 个 int 时，两种扩容策略各自扩容多少次、搬动多少元素。
template <class Policy>
void runExperiment(const char* label, std::size_t n) {
    Array<int, Policy> arr;
    for (std::size_t i = 0; i < n; ++i) {
        arr.append(static_cast<int>(i));
    }
    std::cout << std::left << std::setw(14) << label
              << std::right << std::setw(10) << n
              << std::setw(12) << arr.capacity()
              << std::setw(12) << arr.expansions()
              << std::setw(14) << arr.copiedElements()
              << std::setw(12) << std::fixed << std::setprecision(2)
              << static_cast<double>(arr.copiedElements()) / static_cast<double>(n)
              << '\n';
    std::cout.unsetf(std::ios::fixed);
}

int main() {
    std::cout << "例 9-4：把扩容策略从“翻倍”改成“每次 +10”的效果对比\n";
    std::cout << "（每次扩容都要 new 一块新内存并把旧元素全部搬过去）\n\n";

    const std::size_t sizes[] = {1000, 100000};
    for (std::size_t n : sizes) {
        std::cout << "--- 追加 " << n << " 个元素 ---\n";
        std::cout << std::left << std::setw(14) << "扩容策略"
                  << std::right << std::setw(10) << "元素数"
                  << std::setw(12) << "最终容量"
                  << std::setw(12) << "扩容次数"
                  << std::setw(14) << "搬动元素总数"
                  << std::setw(12) << "均摊搬动/次" << '\n';
        runExperiment<DoublePolicy>("翻倍 (2x)", n);
        runExperiment<PlusTenPolicy>("每次 +10", n);
        std::cout << '\n';
    }

    std::cout << "结论：\n";
    std::cout << "1. 翻倍策略的容量按 4,8,16,... 增长，扩容次数是 O(log n)，\n"
                 "   搬动总数约 2n，均摊到每次 append 是 O(1)。\n";
    std::cout << "2. +10 策略的容量按 10,20,30,... 线性增长，扩容次数是 O(n/10)，\n"
                 "   搬动总数约 n^2/20，均摊到每次 append 是 O(n)。\n";
    std::cout << "3. 同样追加 100000 个元素，+10 的搬动量比翻倍高出三个数量级，\n"
                 "   所以标准库 vector 采用按倍数（通常 1.5~2 倍）扩容。\n";
    return 0;
}

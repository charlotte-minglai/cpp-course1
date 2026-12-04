#include <iostream>

namespace {

struct SortStats {
    int passes;
    long long comparisons;
};

void printArray(const int a[], int n) {
    std::cout << "[ ";
    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << ' ';
    }
    std::cout << "]\n";
}

// earlyExit = true：某一趟没有发生任何交换，说明已经有序，立即结束。
// earlyExit = false：无论是否有序都老老实实跑满 n-1 趟，作为对照。
SortStats bubbleSort(int a[], int n, bool earlyExit) {
    SortStats stats{0, 0};
    for (int pass = 1; pass <= n - 1; ++pass) {
        bool swapped = false;
        for (int j = 0; j < n - pass; ++j) {
            ++stats.comparisons;
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swapped = true;
            }
        }
        ++stats.passes;
        if (earlyExit && !swapped) {
            break;
        }
    }
    return stats;
}

void runCase(const char* name, const int original[], int n, bool verbose) {
    std::cout << "--- " << name << " ---\n初始: ";
    printArray(original, n);

    int withEarly[32];
    int withoutEarly[32];
    for (int i = 0; i < n; ++i) {
        withEarly[i] = original[i];
        withoutEarly[i] = original[i];
    }

    SortStats early = bubbleSort(withEarly, n, true);
    SortStats full = bubbleSort(withoutEarly, n, false);

    std::cout << "提前收工版: " << early.passes << " 趟，比较 " << early.comparisons << " 次\n";
    std::cout << "跑满对照版: " << full.passes << " 趟，比较 " << full.comparisons << " 次\n";

    if (verbose) {
        std::cout << "提前收工版每一趟的结果：\n";
        int trace[32];
        for (int i = 0; i < n; ++i) {
            trace[i] = original[i];
        }
        for (int pass = 1; pass <= early.passes; ++pass) {
            bool swapped = false;
            for (int j = 0; j < n - pass; ++j) {
                if (trace[j] > trace[j + 1]) {
                    int temp = trace[j];
                    trace[j] = trace[j + 1];
                    trace[j + 1] = temp;
                    swapped = true;
                }
            }
            std::cout << "  第 " << pass << " 趟后: ";
            printArray(trace, n);
            if (!swapped) {
                std::cout << "  （本趟没有交换，判定有序，提前结束）\n";
            }
        }
    }
    std::cout << "最终: ";
    printArray(withEarly, n);
    std::cout << '\n';
}

} // namespace

int main() {
    std::cout << "进阶题 4：构造“几乎有序”数组，验证 bubbleSort 提前收工\n\n";

    const int sorted[] = {1, 2, 3, 4, 5, 6, 7, 8};
    const int nearlySorted[] = {1, 2, 3, 4, 5, 7, 6, 8}; // 只有 7 和 6 一处逆序
    const int reversed[] = {8, 7, 6, 5, 4, 3, 2, 1};     // 完全逆序
    const int randomish[] = {5, 2, 8, 1, 7, 3, 6, 4};

    runCase("完全有序", sorted, 8, false);
    runCase("几乎有序（只交换 7 和 6）", nearlySorted, 8, true);
    runCase("完全逆序", reversed, 8, false);
    runCase("一般乱序", randomish, 8, false);

    std::cout << "结论：带 swapped 标志的冒泡排序在“完全有序”时只跑 1 趟，\n"
                 "在“几乎有序”时 2 趟就收工；而对照版无论数据如何都跑满 n-1=7 趟。\n"
                 "对于基本有序的数据，提前收工版可以把最好情况从 O(n^2) 降到 O(n)。\n";
    return 0;
}

#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>

namespace {

void swapInt(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

long long bubbleComparisons = 0;

void bubbleSort(int a[], int n) {
    for (int pass = 0; pass < n - 1; ++pass) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; ++j) {
            ++bubbleComparisons;
            if (a[j] > a[j + 1]) {
                swapInt(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

long long quickComparisons = 0;

// 快速排序（Lomuto 划分）：选最后一个元素为基准，
// 把小于基准的元素放到左边，再对左右两段递归。
void quickSort(int a[], int low, int high) {
    if (low >= high) {
        return;
    }
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        ++quickComparisons;
        if (a[j] < pivot) {
            ++i;
            swapInt(a[i], a[j]);
        }
    }
    swapInt(a[i + 1], a[high]);
    int pivotIndex = i + 1;
    quickSort(a, low, pivotIndex - 1);
    quickSort(a, pivotIndex + 1, high);
}

long long mergeComparisons = 0;

// 归并排序：先递归排好左右两半，再线性合并到临时数组，最后拷回。
void mergeSort(int a[], int low, int high, int temp[]) {
    if (low >= high) {
        return;
    }
    int mid = low + (high - low) / 2;
    mergeSort(a, low, mid, temp);
    mergeSort(a, mid + 1, high, temp);

    int i = low;
    int j = mid + 1;
    int k = low;
    while (i <= mid && j <= high) {
        ++mergeComparisons;
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = a[i++];
    }
    while (j <= high) {
        temp[k++] = a[j++];
    }
    for (int p = low; p <= high; ++p) {
        a[p] = temp[p];
    }
}

bool isSorted(const int a[], int n) {
    for (int i = 1; i < n; ++i) {
        if (a[i - 1] > a[i]) {
            return false;
        }
    }
    return true;
}

std::vector<int> makeData(int n) {
    std::vector<int> data(static_cast<std::size_t>(n));
    unsigned int seed = 20261234u;
    for (int i = 0; i < n; ++i) {
        seed = seed * 1103515245u + 12345u; // 简单的线性同余伪随机数
        data[static_cast<std::size_t>(i)] = static_cast<int>((seed >> 16) % 100000u);
    }
    return data;
}

void printSummary(const char* name, long long comparisons, double milliseconds, bool sorted) {
    std::cout << std::left << std::setw(12) << name
              << std::right << std::setw(14) << comparisons
              << std::setw(14) << std::fixed << std::setprecision(2) << milliseconds
              << std::setw(10) << (sorted ? "是" : "否") << '\n';
}

} // namespace

int main() {
    const int n = 5000;
    std::vector<int> base = makeData(n);
    std::vector<int> work(static_cast<std::size_t>(n));

    std::cout << "挑战题 6：三种 O(n^2) 排序与快速排序、归并排序的对比\n";
    std::cout << "数据：5000 个 [0,100000) 的伪随机整数\n\n";
    std::cout << std::left << std::setw(12) << "算法"
              << std::right << std::setw(14) << "比较次数"
              << std::setw(14) << "耗时(ms)"
              << std::setw(10) << "有序?" << '\n';

    work = base;
    auto t1 = std::chrono::steady_clock::now();
    bubbleSort(work.data(), n);
    auto t2 = std::chrono::steady_clock::now();
    double bubbleMs = std::chrono::duration<double, std::milli>(t2 - t1).count();
    printSummary("冒泡排序", bubbleComparisons, bubbleMs, isSorted(work.data(), n));

    work = base;
    t1 = std::chrono::steady_clock::now();
    quickSort(work.data(), 0, n - 1);
    t2 = std::chrono::steady_clock::now();
    double quickMs = std::chrono::duration<double, std::milli>(t2 - t1).count();
    printSummary("快速排序", quickComparisons, quickMs, isSorted(work.data(), n));

    work = base;
    std::vector<int> temp(static_cast<std::size_t>(n));
    t1 = std::chrono::steady_clock::now();
    mergeSort(work.data(), 0, n - 1, temp.data());
    t2 = std::chrono::steady_clock::now();
    double mergeMs = std::chrono::duration<double, std::milli>(t2 - t1).count();
    printSummary("归并排序", mergeComparisons, mergeMs, isSorted(work.data(), n));

    std::cout << "\n比较次数之比（以冒泡为 1）：快速排序约 1/"
              << static_cast<long long>(bubbleComparisons / quickComparisons)
              << "，归并排序约 1/"
              << static_cast<long long>(bubbleComparisons / mergeComparisons) << "。\n";
    std::cout << "快速排序平均 O(n log n)，最坏（每次划分极不均衡）退化为 O(n^2)；\n"
                 "归并排序稳定地 O(n log n)，但需要 O(n) 额外空间。\n";
    return 0;
}

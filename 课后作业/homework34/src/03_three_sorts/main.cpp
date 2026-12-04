#include <iostream>

namespace {

void printArray(const int a[], int n) {
    std::cout << "[ ";
    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << ' ';
    }
    std::cout << "]\n";
}

// 冒泡排序：相邻元素两两比较，逆序就交换。
// 每一趟结束，当前未排序部分的最大值“冒”到末尾。
void bubbleSort(int a[], int n) {
    for (int pass = 1; pass <= n - 1; ++pass) {
        for (int j = 0; j < n - pass; ++j) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
        std::cout << "  第 " << pass << " 趟后: ";
        printArray(a, n);
    }
}

// 插入排序：把 a[i] 插入到前面已经有序的 a[0..i-1] 中的合适位置。
// 每一趟结束，前缀 a[0..i] 有序。
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
        std::cout << "  插入 a[" << i << "]=" << key << " 后: ";
        printArray(a, n);
    }
}

// 选择排序：每一趟在未排序区间找最小值，与区间第一个元素交换。
// 每一趟结束，前缀多一个最终位置的元素。
void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = a[i];
            a[i] = a[minIndex];
            a[minIndex] = temp;
        }
        std::cout << "  第 " << i + 1 << " 趟后: ";
        printArray(a, n);
    }
}

void runOne(const char* name, void (*sortFunc)(int[], int), const int original[], int n) {
    int work[16];
    for (int i = 0; i < n; ++i) {
        work[i] = original[i];
    }
    std::cout << name << "，初始: ";
    printArray(work, n);
    sortFunc(work, n);
    std::cout << "  最终:   ";
    printArray(work, n);
    std::cout << '\n';
}

} // namespace

int main() {
    const int original[] = {8, 5, 2, 4, 3};
    const int n = static_cast<int>(sizeof(original) / sizeof(original[0]));

    std::cout << "进阶题 3：对 8 5 2 4 3 分别运行三种排序，打印每趟中间结果\n\n";
    runOne("冒泡排序 bubbleSort", bubbleSort, original, n);
    runOne("插入排序 insertionSort", insertionSort, original, n);
    runOne("选择排序 selectionSort", selectionSort, original, n);

    std::cout << "三种排序最终都得到 [ 2 3 4 5 8 ]，但中间过程不同：\n"
                 "冒泡每趟把最大值送到末尾；插入每趟扩大有序前缀；\n"
                 "选择每趟把未排序区间的最小值放到该区间开头（即最终位置）。\n";
    return 0;
}

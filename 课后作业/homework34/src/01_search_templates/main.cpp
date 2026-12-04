#include <iostream>
#include <string>

// 顺序查找：从头到尾逐个比较，找到返回下标，找不到返回 -1。
// 只要求 T 支持 ==。
template <class T>
int seqSearch(const T arr[], int n, const T& key) {
    for (int i = 0; i < n; ++i) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

// 二分查找：要求数组按 < 升序排好。
// 只用 == 判断命中、用 < 决定往哪半边找，完全不要求 T 支持 >。
template <class T>
int binSearch(const T arr[], int n, const T& key) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2; // 防止 low + high 溢出
        if (arr[mid] == key) {
            return mid;
        }
        if (arr[mid] < key) {
            low = mid + 1;   // 中间值比 key 小，key 只可能在右半区
        } else {
            high = mid - 1;  // 否则 key 只可能在左半区
        }
    }
    return -1;
}

// 一个只提供 == 和 < 的类型，用来证明 binSearch 不需要 >。
struct Version {
    int major;
    int minor;
};

bool operator==(const Version& lhs, const Version& rhs) {
    return lhs.major == rhs.major && lhs.minor == rhs.minor;
}

bool operator<(const Version& lhs, const Version& rhs) {
    if (lhs.major != rhs.major) {
        return lhs.major < rhs.major;
    }
    return lhs.minor < rhs.minor;
}

std::ostream& operator<<(std::ostream& os, const Version& v) {
    return os << v.major << '.' << v.minor;
}

template <class T>
void testSearch(const std::string& title, const T arr[], int n, const T& key) {
    int seqIndex = seqSearch(arr, n, key);
    int binIndex = binSearch(arr, n, key);
    std::cout << title << " 查找 " << key << "：顺序查找下标=" << seqIndex
              << "，二分查找下标=" << binIndex;
    if (seqIndex == -1) {
        std::cout << "（不存在）";
    }
    std::cout << '\n';
}

int main() {
    std::cout << "基础题 1：seqSearch 与 binSearch 函数模板验证\n\n";

    int numbers[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    const int numberCount = static_cast<int>(sizeof(numbers) / sizeof(numbers[0]));
    std::cout << "有序数组: 2 5 8 12 16 23 38 56 72 91\n";
    testSearch("int", numbers, numberCount, 23);
    testSearch("int", numbers, numberCount, 2);
    testSearch("int", numbers, numberCount, 91);
    testSearch("int", numbers, numberCount, 7);

    std::cout << '\n';
    std::string words[] = {"apple", "banana", "cherry", "grape", "orange"};
    const int wordCount = static_cast<int>(sizeof(words) / sizeof(words[0]));
    std::cout << "有序字符串数组: apple banana cherry grape orange\n";
    testSearch("string", words, wordCount, std::string("cherry"));
    testSearch("string", words, wordCount, std::string("pear"));

    std::cout << '\n';
    Version versions[] = {{1, 0}, {1, 5}, {2, 0}, {2, 3}, {3, 1}};
    const int versionCount = static_cast<int>(sizeof(versions) / sizeof(versions[0]));
    std::cout << "有序 Version 数组: 1.0 1.5 2.0 2.3 3.1\n";
    Version target{2, 3};
    testSearch("Version", versions, versionCount, target);
    Version missing{9, 9};
    testSearch("Version", versions, versionCount, missing);

    std::cout << "\n说明：Version 只定义了 == 和 <，没有定义 >，\n"
                 "两个模板仍然都能正常实例化，说明查找只依赖这两种比较。\n";
    return 0;
}

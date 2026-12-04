// 挑战题 3：手写 constexpr 版“std::array 排序”
// std::sort 在 C++17 不是 constexpr，这里自己实现插入排序，
// 让排序在编译期完成，并用 static_assert 验证结果。
#include <array>
#include <iostream>

constexpr int N = 10;

// 按数组长度自动推导，支持任意大小的 std::array
template <std::size_t M>
constexpr std::array<int, M> insertion_sort(std::array<int, M> a) {
    for (std::size_t i = 1; i < M; ++i) {
        int key = a[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
    return a;
}

constexpr std::array<int, N> make_input() {
    return std::array<int, N>{42, 7, 19, 3, 88, 1, 23, 56, 4, 15};
}

constexpr std::array<int, N> SORTED = insertion_sort(make_input());

// 编译期检查：每个元素都不大于后一个元素
constexpr bool is_sorted(const std::array<int, N>& a) {
    for (int i = 1; i < N; ++i) {
        if (a[i - 1] > a[i]) {
            return false;
        }
    }
    return true;
}

static_assert(is_sorted(SORTED), "编译期排序结果必须有序");
static_assert(SORTED[0] == 1 && SORTED[1] == 3 && SORTED[2] == 4, "最小三个元素");
static_assert(SORTED[7] == 42 && SORTED[8] == 56 && SORTED[9] == 88, "最大三个元素");

// 再验证一个带重复元素的数组
constexpr std::array<int, 6> DUP = insertion_sort(std::array<int, 6>{5, 2, 5, 1, 2, 0});
static_assert(DUP[0] == 0 && DUP[1] == 1 && DUP[2] == 2 &&
              DUP[3] == 2 && DUP[4] == 5 && DUP[5] == 5, "重复元素也要正确");

int main() {
    std::cout << "排序前：";
    for (int v : make_input()) {
        std::cout << v << ' ';
    }
    std::cout << "\n排序后（编译期完成）：";
    for (int v : SORTED) {
        std::cout << v << ' ';
    }
    std::cout << "\n带重复元素 [5 2 5 1 2 0] 排序：";
    for (int v : DUP) {
        std::cout << v << ' ';
    }
    std::cout << '\n';
    return 0;
}

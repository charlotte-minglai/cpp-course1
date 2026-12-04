// 教材 §2.5.1 例 2 的 typedef 写法，逐一改写为 using
#include <iostream>
#include <type_traits>

// ---------- typedef 版本 ----------
typedef unsigned long long IDType;        // 简单类型别名
typedef int (*BinaryOp)(int, int);         // 函数指针别名
typedef int IntArray10[10];                // 数组类型别名
struct Point { int x; int y; };
typedef Point PointAlias;                  // 结构体别名

// ---------- using 版本（与上面一一对应） ----------
using IDType2 = unsigned long long;
using BinaryOp2 = int (*)(int, int);
using IntArray10_2 = int[10];
using PointAlias2 = Point;

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

int main() {
    IDType id = 2025302183225UL;
    IDType2 id2 = id;

    BinaryOp op = add;
    BinaryOp2 op2 = sub;

    IntArray10 arr{};
    IntArray10_2 arr2{};
    for (int i = 0; i < 10; ++i) {
        arr[i] = i;
        arr2[i] = i * 2;
    }

    Point p{1, 2};
    PointAlias2 q = p;

    std::cout << "IDType 与 IDType2 是同一类型吗？"
              << (std::is_same<IDType, IDType2>::value ? "是" : "否") << "\n";
    std::cout << "id = " << id2 << "，sizeof(IDType) = " << sizeof(IDType) << "\n";
    std::cout << "op(2, 3) = " << op(2, 3) << "，op2(9, 4) = " << op2(9, 4) << "\n";
    std::cout << "arr[9] = " << arr[9] << "，arr2[9] = " << arr2[9]
              << "，sizeof(IntArray10) = " << sizeof(IntArray10) << "\n";
    std::cout << "PointAlias2 q = (" << q.x << ", " << q.y << ")\n";
    std::cout << "四种写法都用 using 重写后，语义与 typedef 完全一致。\n";
    return 0;
}

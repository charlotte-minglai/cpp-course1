// 课堂练习2：指针运算
// 验证指针加、减一个整数以及两个指针相减的结果。
#include <cstddef>
#include <iostream>
using namespace std;

int main()
{
    short score[10] = {84, 65, 77, 60, 88, 86, 92, 93, 70, 66};

    // 1. short 指针加、减一个整数
    short *p1 = &score[0];
    cout << "sizeof(short) = " << sizeof(short) << " bytes\n";
    cout << "p1      = " << static_cast<void *>(p1) << '\n';
    cout << "p1 + 1  = " << static_cast<void *>(p1 + 1) << '\n';
    cout << "p1 - 1  = " << static_cast<void *>(p1 - 1) << '\n';
    cout << "(p1 + 1) - p1 = " << (p1 + 1) - p1 << " element(s)\n";
    cout << "byte distance = "
         << reinterpret_cast<char *>(p1 + 1) - reinterpret_cast<char *>(p1)
         << " byte(s)\n";

    p1++; // p1 now points to score[1]
    cout << "after p1++: p1 = " << static_cast<void *>(p1)
         << ", *p1 = " << *p1 << '\n';
    p1--; // p1 points to score[0] again
    cout << "after p1--: p1 = " << static_cast<void *>(p1)
         << ", *p1 = " << *p1 << "\n\n";

    // 2. long 指针加、减一个整数
    long *p2 = reinterpret_cast<long *>(&score[0]);
    cout << "sizeof(long) = " << sizeof(long) << " bytes\n";
    cout << "p2      = " << static_cast<void *>(p2) << '\n';
    cout << "p2 + 1  = " << static_cast<void *>(p2 + 1) << '\n';
    cout << "p2 - 1  = " << static_cast<void *>(p2 - 1) << '\n';
    cout << "(p2 + 1) - p2 = " << (p2 + 1) - p2 << " element(s)\n";
    cout << "byte distance = "
         << reinterpret_cast<char *>(p2 + 1) - reinterpret_cast<char *>(p2)
         << " byte(s)\n\n";

    // 3. 两个 short 指针相减
    short *p3 = &score[0];
    short *p4 = score + 4;
    cout << "p3 = " << static_cast<void *>(p3)
         << ", p4 = " << static_cast<void *>(p4) << '\n';
    cout << "p4 - p3 = " << p4 - p3 << " element(s)\n\n";

    // 4. 两个 long 指针相减
    long *p5 = reinterpret_cast<long *>(&score[0]);
    long *p6 = reinterpret_cast<long *>(score + 4);
    cout << "p5 = " << static_cast<void *>(p5)
         << ", p6 = " << static_cast<void *>(p6) << '\n';
    cout << "p6 - p5 = " << p6 - p5 << " element(s)\n";
    cout << "byte distance = "
         << reinterpret_cast<char *>(p6) - reinterpret_cast<char *>(p5)
         << " byte(s)\n";
    return 0;
}

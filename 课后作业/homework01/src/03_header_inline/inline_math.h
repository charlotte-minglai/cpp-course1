#ifndef INLINE_MATH_H
#define INLINE_MATH_H

// 头文件中的 inline 函数：每个包含它的翻译单元都能看到定义，
// 链接器把同名同内容的副本合并为一份（COMDAT），不会重复定义。
inline int imax(int a, int b) {
    return a > b ? a : b;
}

inline int imin(int a, int b) {
    return a < b ? a : b;
}

inline int igcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

#endif

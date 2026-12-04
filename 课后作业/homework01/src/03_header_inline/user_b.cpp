#include "inline_math.h"

// 翻译单元 B：同样包含头文件，使用 imin 与 igcd
int use_b(int a, int b) {
    return imin(a, b) + igcd(a, b);
}

const void* imax_address_b() {
    return reinterpret_cast<const void*>(&imax);
}

#include "inline_math.h"

// 翻译单元 A：使用 imax 与 igcd
int use_a(int a, int b) {
    return imax(a, b) + igcd(a, b);
}

const void* imax_address_a() {
    return reinterpret_cast<const void*>(&imax);
}

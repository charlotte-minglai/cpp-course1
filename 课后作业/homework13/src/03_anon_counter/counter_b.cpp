// 翻译单元 B：这里也定义了同名 counter，但它属于另一个匿名命名空间，
// 与 counter_a.cpp 中的 counter 完全不冲突。
namespace {
int counter = 100;        // 故意给不同初值，便于观察两个计数器互不影响
}

void bumpB() {
    ++counter;
}

int getB() {
    return counter;
}

const int* addressB() {
    return &counter;
}

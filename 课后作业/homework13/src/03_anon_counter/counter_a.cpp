// 翻译单元 A：匿名命名空间中的 counter 只在本文件内可见。
namespace {
int counter = 0;          // 内部链接，等价于 C 语言的 static int counter
}

void bumpA() {
    ++counter;
}

int getA() {
    return counter;
}

const int* addressA() {
    return &counter;
}

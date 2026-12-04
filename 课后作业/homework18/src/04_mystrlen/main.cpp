// 进阶题 4：myStrlen(const char* s) 统计 C 字符串长度
#include <iostream>
#include <cstddef>
#include <cstring>
using namespace std;

// 从首字符开始逐字节扫描，直到遇到 '\0'；返回的是字节数，不是字符（码点）数
size_t myStrlen(const char* s) {
    const char* p = s;
    while (*p != '\0') {
        ++p;
    }
    return static_cast<size_t>(p - s);
}

int main() {
    const char* tests[] = {"", "a", "Hello", "Hello, world!", "C++"};
    for (int i = 0; i < 5; ++i) {
        cout << "\"" << tests[i] << "\" 长度 = " << myStrlen(tests[i]) << endl;
    }

    cout << "与标准 strlen 对比："
         << (myStrlen("Hello, world!") == strlen("Hello, world!") ? "一致" : "不一致")
         << endl;

    // 注意：myStrlen 不检查空指针，调用者必须保证 s != nullptr
    return 0;
}

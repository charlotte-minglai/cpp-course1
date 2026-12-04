// 挑战题 2：用 sizeof / offsetof 观察结构体内存对齐
// 规则：每个成员的偏移是其对齐要求的整数倍，结构体总大小是最大对齐的整数倍。
#include <cstddef>
#include <iostream>

struct A {          // char, int, char
    char c1;
    int i;
    char c2;
};

struct B {          // 调整顺序：int, char, char
    int i;
    char c1;
    char c2;
};

struct C {          // char, double, int
    char c;
    double d;
    int i;
};

struct D {          // 嵌套 + 数组
    char tag;
    A a;
    short s;
};

// 关闭填充（编译器扩展），用于对比
#pragma pack(push, 1)
struct PackedA {
    char c1;
    int i;
    char c2;
};
#pragma pack(pop)

int main() {
    std::cout << "struct A { char; int; char; }\n";
    std::cout << "  sizeof = " << sizeof(A)
              << "，alignof = " << alignof(A) << '\n';
    std::cout << "  offsetof(c1) = " << offsetof(A, c1)
              << "，offsetof(i) = " << offsetof(A, i)
              << "，offsetof(c2) = " << offsetof(A, c2) << '\n';

    std::cout << "\nstruct B { int; char; char; }（重排后更紧凑）\n";
    std::cout << "  sizeof = " << sizeof(B)
              << "，alignof = " << alignof(B) << '\n';
    std::cout << "  offsetof(i) = " << offsetof(B, i)
              << "，offsetof(c1) = " << offsetof(B, c1)
              << "，offsetof(c2) = " << offsetof(B, c2) << '\n';

    std::cout << "\nstruct C { char; double; int; }\n";
    std::cout << "  sizeof = " << sizeof(C)
              << "，alignof = " << alignof(C) << '\n';
    std::cout << "  offsetof(c) = " << offsetof(C, c)
              << "，offsetof(d) = " << offsetof(C, d)
              << "，offsetof(i) = " << offsetof(C, i) << '\n';

    std::cout << "\nstruct D { char; A; short; }\n";
    std::cout << "  sizeof = " << sizeof(D)
              << "，alignof = " << alignof(D) << '\n';

    std::cout << "\n#pragma pack(1) 的 PackedA\n";
    std::cout << "  sizeof = " << sizeof(PackedA)
              << "，offsetof(i) = " << offsetof(PackedA, i) << '\n';

    std::cout << "\n结论：A 为了 int 的 4 字节对齐在 c1 后填充 3 字节，\n"
              << "      总大小再补齐到 4 的倍数；B 重排后只需 8 字节。\n";
    return 0;
}

// 基础题 2：找出 if-else 配对错位 bug
// 经典“悬垂 else”：不写花括号时，else 永远与离它最近的、尚未配对的 if 结合。
#include <iostream>
#include <string>

// 有 bug 的版本：本意是“a>0 且 b>0 输出 A，否则输出 B”，
// 但 else 实际配给了内层 if (b > 0)。
std::string buggy(int a, int b) {
    std::string out;
    if (a > 0)
        if (b > 0)
            out = "A";
    else
        out = "B";
    return out.empty() ? "（无输出）" : out;
}

// 修正版一：给内层 if 补上 else，并给外层 if 加花括号，语义才完整
std::string fixed_outer(int a, int b) {
    std::string out;
    if (a > 0) {
        if (b > 0) {
            out = "A";
        } else {
            out = "B";
        }
    } else {
        out = "B";
    }
    return out.empty() ? "（无输出）" : out;
}

// 修正版二：用逻辑与合并条件，彻底消除嵌套歧义
std::string fixed_and(int a, int b) {
    if (a > 0 && b > 0) {
        return "A";
    }
    return "B";
}

// 另一种“配对错位”：漏写花括号导致第二条语句永远执行
void braces_trap(int x) {
    std::cout << "  braces_trap(" << x << ") -> ";
    if (x > 0)
        std::cout << "正";
    std::cout << "数\n";  // 这一句不受 if 控制，x<=0 时也会打印
}

int main() {
    std::cout << "a=1, b=-1：buggy = " << buggy(1, -1)
              << "，fixed_outer = " << fixed_outer(1, -1)
              << "，fixed_and = " << fixed_and(1, -1) << '\n';
    std::cout << "a=-1, b=1：buggy = " << buggy(-1, 1)
              << "，fixed_outer = " << fixed_outer(-1, 1)
              << "，fixed_and = " << fixed_and(-1, 1) << '\n';
    std::cout << "a=-1, b=-1：buggy = " << buggy(-1, -1)
              << "，fixed_outer = " << fixed_outer(-1, -1)
              << "，fixed_and = " << fixed_and(-1, -1) << '\n';
    std::cout << "a=1, b=1：buggy = " << buggy(1, 1)
              << "，fixed_outer = " << fixed_outer(1, 1)
              << "，fixed_and = " << fixed_and(1, 1) << '\n';

    std::cout << "\n漏写花括号的陷阱：\n";
    braces_trap(5);
    braces_trap(-5);
    return 0;
}

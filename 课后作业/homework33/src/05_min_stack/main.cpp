#include "min_stack.h"

#include <iostream>
#include <string>

namespace {

std::string join(const std::vector<int>& values) {
    if (values.empty()) {
        return "[]";
    }
    std::string text = "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i != 0) {
            text += ", ";
        }
        text += std::to_string(values[i]);
    }
    text += "]";
    return text;
}

void printState(const MinStack<int>& st, const std::string& operation) {
    std::cout << std::left;
    std::cout.width(16);
    std::cout << operation << " 主栈=" << join(st.data())
              << " 辅助栈=" << join(st.minAux());
    if (!st.empty()) {
        std::cout << " top=" << st.top() << " getMin=" << st.getMin();
    }
    std::cout << '\n';
}

} // namespace

int main() {
    MinStack<int> st;

    std::cout << "挑战题 5：用辅助栈实现 O(1) 的 getMin()\n\n";
    std::cout << "栈顶在右侧；辅助栈第 i 层保存主栈前 i 层的最小值。\n\n";

    // 一组覆盖“重复最小值”和“弹出最小值”的固定操作
    const int values[] = {3, 1, 4, 1, 5};
    for (int value : values) {
        st.push(value);
        printState(st, "push " + std::to_string(value));
    }

    std::cout << '\n';
    while (!st.empty()) {
        printState(st, "pop");
        st.pop();
    }

    std::cout << "\n演示结束：每次 getMin() 都直接读辅助栈栈顶，时间复杂度 O(1)，\n"
                 "空间上每个元素多存一个最小值，额外 O(n)。\n";
    return 0;
}

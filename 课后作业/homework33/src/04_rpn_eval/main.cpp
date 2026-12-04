#include "stack.h"

#include <iostream>
#include <sstream>
#include <string>

namespace {

bool isOperator(const std::string& token) {
    return token == "+" || token == "-" || token == "*" || token == "/" || token == "^";
}

int intPower(int base, int exponent) {
    int result = 1;
    for (int i = 0; i < exponent; ++i) {
        result *= base;
    }
    return result;
}

// 把栈中元素按“栈底 ... 栈顶”打印出来，便于观察每一步
void printStack(Stack<int>& st) {
    // 用递归从栈底取到栈顶：先弹出、递归、再压回
    if (st.empty()) {
        return;
    }
    int value = st.top();
    st.pop();
    printStack(st);
    std::cout << value << ' ';
    st.push(value);
}

} // namespace

int main() {
    std::cout << "例 9-9：利用栈计算后缀表达式（逆波兰式）\n";
    std::cout << "支持 + - * / ^ 和整数，例如：3 5 + 2 ^\n";
    std::cout << "请输入后缀表达式: ";

    std::string line;
    if (!std::getline(std::cin, line) || line.empty()) {
        std::cout << "没有输入，程序结束。\n";
        return 0;
    }

    std::cout << "\n后缀表达式: " << line << "\n";
    std::istringstream input(line);
    Stack<int> st;
    std::string token;
    int step = 0;

    while (input >> token) {
        ++step;
        if (isOperator(token)) {
            if (st.size() < 2) {
                std::cout << "错误：运算符 " << token << " 的操作数不足。\n";
                return 1;
            }
            int right = st.top();
            st.pop();
            int left = st.top();
            st.pop();

            int value = 0;
            if (token == "+") {
                value = left + right;
            } else if (token == "-") {
                value = left - right;
            } else if (token == "*") {
                value = left * right;
            } else if (token == "/") {
                if (right == 0) {
                    std::cout << "错误：除数为 0。\n";
                    return 1;
                }
                value = left / right;
            } else { // "^"
                if (right < 0) {
                    std::cout << "错误：本题不支持负指数。\n";
                    return 1;
                }
                value = intPower(left, right);
            }

            st.push(value);
            std::cout << "第 " << step << " 步: 弹出 " << left << " 和 " << right
                      << "，计算 " << left << ' ' << token << ' ' << right
                      << " = " << value << "，入栈。栈(底->顶): ";
            printStack(st);
            std::cout << '\n';
        } else {
            std::istringstream numberStream(token);
            int number = 0;
            if (!(numberStream >> number)) {
                std::cout << "错误：无法识别的记号 \"" << token << "\"。\n";
                return 1;
            }
            st.push(number);
            std::cout << "第 " << step << " 步: 读到数字 " << number << "，入栈。栈(底->顶): ";
            printStack(st);
            std::cout << '\n';
        }
    }

    if (st.size() != 1) {
        std::cout << "错误：表达式不合法，结束时栈中有 " << st.size() << " 个元素。\n";
        return 1;
    }

    std::cout << "\n计算结果: " << st.top() << '\n';
    return 0;
}

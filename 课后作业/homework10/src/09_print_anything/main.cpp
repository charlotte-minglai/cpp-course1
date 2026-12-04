// 通用 print：可变参数模板 + 重载 + 折叠表达式，打印任意可输出类型
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

// 普通类型：直接交给 operator<<
template <typename T>
void printValue(const T& value) {
    std::cout << value;
}

// vector：递归打印元素
template <typename T>
void printValue(const std::vector<T>& values) {
    std::cout << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i) std::cout << ", ";
        printValue(values[i]);
    }
    std::cout << "]";
}

// pair：打印 (first, second)
template <typename A, typename B>
void printValue(const std::pair<A, B>& p) {
    std::cout << "(";
    printValue(p.first);
    std::cout << ", ";
    printValue(p.second);
    std::cout << ")";
}

// map：打印 {key=value, ...}
template <typename K, typename V>
void printValue(const std::map<K, V>& m) {
    std::cout << "{";
    bool first = true;
    for (const auto& kv : m) {
        if (!first) std::cout << ", ";
        printValue(kv.first);
        std::cout << "=";
        printValue(kv.second);
        first = false;
    }
    std::cout << "}";
}

// 任意个参数，用 " | " 分隔；折叠表达式依次展开
template <typename... Args>
void printAnything(const Args&... args) {
    bool first = true;
    auto one = [&](const auto& value) {
        if (!first) std::cout << " | ";
        printValue(value);
        first = false;
    };
    (one(args), ...);
    std::cout << "\n";
}

int main() {
    printAnything(42);
    printAnything(42, 3.14, std::string("hello"));
    printAnything("C 字符串", 'A', true);
    printAnything(std::vector<int>{1, 2, 3});
    printAnything(std::vector<std::string>{"珞珈", "东湖"});
    printAnything(std::make_pair(1, std::string("one")));
    printAnything(std::map<std::string, int>{{"alice", 20}, {"bob", 21}});
    printAnything(7, std::vector<int>{8, 9}, std::make_pair(10, 11));

    std::cout << "C++20 可写成 void printAnything(const auto&... args)，"
                 "本机 GCC 8.1 不支持缩写函数模板，这里用 C++17 的可变参数模板实现。\n";
    return 0;
}

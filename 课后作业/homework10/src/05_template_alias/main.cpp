// 用 using 写模板别名：给“带参数的族”起名字
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

template <typename T>
using Vec = std::vector<T>;                     // Vec<int> == vector<int>

template <typename T>
using Matrix = std::vector<Vec<T>>;             // 二维矩阵

template <typename K, typename V>
using Dict = std::map<K, V>;                    // 字典

template <typename T>
using Ptr = std::shared_ptr<T>;                 // 共享指针

int main() {
    static_assert(std::is_same<Vec<int>, std::vector<int>>::value,
                  "Vec<int> 应等于 vector<int>");

    Matrix<int> grid{{1, 2, 3}, {4, 5, 6}};
    std::cout << "Matrix<int> " << grid.size() << " 行 "
              << grid[0].size() << " 列：\n";
    for (const auto& row : grid) {
        for (int v : row) std::cout << v << " ";
        std::cout << "\n";
    }

    Vec<std::string> names{"珞珈", "东湖"};
    std::cout << "Vec<string> 元素：";
    for (const auto& n : names) std::cout << n << " ";
    std::cout << "\n";

    Dict<std::string, int> ages{{"alice", 20}, {"bob", 21}};
    std::cout << "Dict<string,int>：alice = " << ages["alice"]
              << "，bob = " << ages["bob"] << "\n";

    Ptr<int> p = std::make_shared<int>(42);
    std::cout << "Ptr<int> 指向 " << *p << "，引用计数 " << p.use_count() << "\n";

    std::cout << "typedef 无法给模板起带参数的别名，using 可以；"
                 "但别名模板不能被特化。\n";
    return 0;
}

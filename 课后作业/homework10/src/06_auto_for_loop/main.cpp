// 用 auto 重写各种 for 循环
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    // 1. 只读遍历：const auto& 避免拷贝
    std::vector<std::string> names{"luojia", "eastlake", "cherry"};
    std::cout << "1) 只读遍历：";
    for (const auto& name : names) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    // 2. 需要修改元素：auto&
    for (auto& name : names) {
        name += "!";
    }
    std::cout << "2) 修改后：";
    for (const auto& name : names) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    // 3. map 遍历：auto 推导出 pair<const Key, Value>
    std::map<std::string, int> ages{{"alice", 20}, {"bob", 21}};
    std::cout << "3) map 遍历：";
    for (const auto& kv : ages) {
        std::cout << kv.first << "=" << kv.second << " ";
    }
    std::cout << "\n";

    // 4. C++17 结构化绑定，进一步省掉 .first/.second
    std::cout << "4) 结构化绑定：";
    for (const auto& [name, age] : ages) {
        std::cout << name << ":" << age << " ";
    }
    std::cout << "\n";

    // 5. 迭代器循环：auto 省掉冗长的 iterator 类型
    std::vector<int> nums{1, 2, 3, 4};
    for (auto it = nums.begin(); it != nums.end(); ++it) {
        *it *= 2;
    }
    std::cout << "5) 迭代器循环后：";
    for (auto n : nums) {
        std::cout << n << " ";
    }
    std::cout << "\n";

    // 注意：auto 单独用时是拷贝，修改副本不影响容器
    for (auto name : names) {
        name = "副本";
    }
    std::cout << "注意：for (auto x : v) 改的是副本，原容器仍是 "
              << names.front() << "\n";
    return 0;
}

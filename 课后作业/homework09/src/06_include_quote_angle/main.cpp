// #include "config.h" 先搜当前目录；<iostream> 只搜系统/编译器头文件目录
#include "config.h"      // 双引号：先当前源文件所在目录，再按 -I 与系统目录
#include <iostream>      // 尖括号：直接搜系统与 -I 指定的目录
#include <vector>

int main() {
    std::cout << "本地头文件 config.h：kBufferSize = " << cfg::kBufferSize
              << "，kName = " << cfg::kName << "\n";

    std::vector<int> data{1, 2, 3};
    int sum = 0;
    for (int v : data) sum += v;
    std::cout << "系统头文件 <vector>：元素和 = " << sum << "\n";

    std::cout << "若把 config.h 写成 <config.h>，编译器默认找不到当前目录，"
                 "需要用 -I. 把当前目录加入搜索路径。\n";
    return 0;
}

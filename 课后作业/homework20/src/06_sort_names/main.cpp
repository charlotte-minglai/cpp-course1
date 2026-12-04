// 挑战题 6：用 vector<string> 存 5 位同学姓名，按字典序排序输出
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

void print(const vector<string>& names) {
    for (size_t i = 0; i < names.size(); ++i) {
        cout << names[i] << (i + 1 == names.size() ? '\n' : ' ');
    }
}

int main() {
    vector<string> names = {"Zhaoliu", "Lisi", "Wangwu", "Zhangsan", "Chenqi"};

    cout << "排序前：";
    print(names);

    sort(names.begin(), names.end());  // 默认按 string 的 operator<，即字典序

    cout << "排序后：";
    print(names);

    cout << "说明：sort 默认升序，比较的是字符串的字典序（逐字符比较编码值）" << endl;
    return 0;
}

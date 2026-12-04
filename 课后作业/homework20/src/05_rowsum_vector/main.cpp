// 进阶题 5：把例 6-2 的 rowSum 改造为接受 vector<vector<int>> 的版本
#include <iostream>
#include <vector>
using namespace std;

// 传入常引用避免拷贝；返回每行之和，不需要再额外传行数
vector<int> rowSum(const vector<vector<int>>& a) {
    vector<int> sums;
    sums.reserve(a.size());
    for (const vector<int>& row : a) {
        int s = 0;
        for (int v : row) {
            s += v;
        }
        sums.push_back(s);
    }
    return sums;
}

void printTable(const vector<vector<int>>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        cout << "  行 " << i << ": ";
        for (size_t j = 0; j < a[i].size(); ++j) {
            cout << a[i][j] << (j + 1 == a[i].size() ? '\n' : ' ');
        }
    }
}

int main() {
    vector<vector<int>> table = {
        {1, 2, 3, 4},
        {2, 3, 4, 5},
        {3, 4, 5, 6}
    };

    cout << "原始二维 vector：" << endl;
    printTable(table);

    vector<int> sums = rowSum(table);
    cout << "各行元素之和：" << endl;
    for (size_t i = 0; i < sums.size(); ++i) {
        cout << "  第 " << i << " 行 sum = " << sums[i] << endl;
    }

    // vector 版本天然支持不等长的行
    vector<vector<int>> ragged = {{1}, {2, 3}, {4, 5, 6}};
    vector<int> raggedSums = rowSum(ragged);
    cout << "不等长行之和：";
    for (size_t i = 0; i < raggedSums.size(); ++i) {
        cout << raggedSums[i] << (i + 1 == raggedSums.size() ? '\n' : ' ');
    }
    return 0;
}

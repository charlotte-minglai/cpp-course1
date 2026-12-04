// 基础题 1：声明存 100 个学生成绩的 vector<double> 并求最高分
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    // 用固定规律生成 100 个 55.0 ~ 100.0 之间的成绩，保证结果可复现
    vector<double> scores(100);
    for (int i = 0; i < 100; ++i) {
        scores[i] = 55.0 + ((i * 37) % 451) / 10.0;
    }

    double best = scores[0];
    for (double s : scores) {
        if (s > best) {
            best = s;
        }
    }

    cout << "成绩个数：" << scores.size() << endl;
    cout << "前 10 个成绩：";
    for (int i = 0; i < 10; ++i) {
        cout << scores[i] << (i == 9 ? '\n' : ' ');
    }
    cout << "循环求得的最高分：" << best << endl;
    cout << "max_element 求得的最高分："
         << *max_element(scores.begin(), scores.end()) << endl;
    return 0;
}

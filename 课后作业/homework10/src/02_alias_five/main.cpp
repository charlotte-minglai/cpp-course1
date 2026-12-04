// 五个自定义类型别名，覆盖数值、容器、函数指针、pair
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

using Celsius = double;                       // 1. 带单位语义的数值类型
using StudentId = unsigned long long;         // 2. 学号
using Scores = std::vector<int>;              // 3. 容器类型
using Callback = void (*)(int);               // 4. 函数指针
using Point = std::pair<int, int>;             // 5. 坐标点

void onEvent(int code) {
    std::cout << "  回调收到事件码 " << code << "\n";
}

double toFahrenheit(Celsius c) {
    return c * 9.0 / 5.0 + 32.0;
}

int total(const Scores& scores) {
    return std::accumulate(scores.begin(), scores.end(), 0);
}

int main() {
    Celsius temp = 26.5;
    StudentId id = 2025302183225ULL;
    Scores scores{90, 85, 77};
    Callback cb = onEvent;
    Point p{3, 4};

    std::cout << "Celsius 26.5 = Fahrenheit " << toFahrenheit(temp) << "\n";
    std::cout << "StudentId = " << id << "\n";
    std::cout << "Scores 总分 = " << total(scores) << "\n";
    cb(200);
    std::cout << "Point = (" << p.first << ", " << p.second << ")\n";

    std::cout << "别名让意图更清楚：Celsius 比裸 double 更能说明单位，"
                 "Scores 比 vector<int> 更能说明含义。\n";
    return 0;
}

// 对比静态生存期与动态生存期
#include <iostream>
#include <string>

struct Tracer {
    std::string name;
    explicit Tracer(const std::string& n) : name(n) {
        std::cout << "  构造 " << name << "\n";
    }
    ~Tracer() { std::cout << "  析构 " << name << "\n"; }
};

Tracer globalObj("全局对象");   // 静态生存期：main 之前构造，main 之后析构

void counterDemo() {
    static int staticCount = 0;  // 静态局部变量：只初始化一次，程序结束才销毁
    int autoCount = 0;           // 自动局部变量：每次进入函数重新创建
    ++staticCount;
    ++autoCount;
    std::cout << "第 " << staticCount << " 次调用：staticCount = " << staticCount
              << "，autoCount = " << autoCount << "\n";
}

void blockLifetime() {
    std::cout << "进入 blockLifetime\n";
    Tracer local("局部对象");            // 动态生存期：离开块即析构
    static Tracer staticLocal("静态局部对象");  // 静态生存期：只构造一次
    std::cout << "离开 blockLifetime\n";
}

int main() {
    std::cout << "main 开始\n";
    for (int i = 0; i < 3; ++i) {
        counterDemo();
    }
    blockLifetime();
    blockLifetime();
    std::cout << "main 结束\n";
    return 0;
}

// 挑战题 ⑥：Operation 基类层次如何支持“新增运算符不改旧代码”
// 说明：本章尚未系统讲虚函数，这里先用最小的虚函数演示开闭原则；
//       第 8 章会把动态绑定讲清楚。旧代码指 Operation 的既有派生类和客户端循环。
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

// 运算基类：只描述“一个二元运算符”的公共接口
class Operation {
public:
    virtual ~Operation() = default;
    virtual char symbol() const = 0;                       // 运算符字符
    virtual const char *name() const = 0;                  // 英文名
    virtual double apply(double a, double b) const = 0;    // 求值
};

class Add : public Operation {
public:
    char symbol() const override { return '+'; }
    const char *name() const override { return "add"; }
    double apply(double a, double b) const override { return a + b; }
};

class Sub : public Operation {
public:
    char symbol() const override { return '-'; }
    const char *name() const override { return "sub"; }
    double apply(double a, double b) const override { return a - b; }
};

class Mul : public Operation {
public:
    char symbol() const override { return '*'; }
    const char *name() const override { return "mul"; }
    double apply(double a, double b) const override { return a * b; }
};

class Div : public Operation {
public:
    char symbol() const override { return '/'; }
    const char *name() const override { return "div"; }
    double apply(double a, double b) const override {
        return b == 0 ? 0 : a / b;      // 教学演示：除零返回 0
    }
};

// ===== 扩展：新增幂运算，只增加这个类，Add/Sub/Mul/Div 一行不改 =====
class Pow : public Operation {
public:
    char symbol() const override { return '^'; }
    const char *name() const override { return "pow"; }
    double apply(double a, double b) const override { return std::pow(a, b); }
};

// 客户端代码：只依赖 Operation 抽象接口。
// 无论增加多少新运算符，这个函数都不需要修改。
void runAll(const vector<unique_ptr<Operation>> &ops, double a, double b) {
    for (const auto &op : ops) {
        cout << a << " " << op->symbol() << " " << b << " = "
             << op->apply(a, b) << "    (" << op->name() << ")" << endl;
    }
}

int main() {
    vector<unique_ptr<Operation>> ops;
    ops.emplace_back(new Add);
    ops.emplace_back(new Sub);
    ops.emplace_back(new Mul);
    ops.emplace_back(new Div);

    cout << "=== before extension ===" << endl;
    runAll(ops, 12, 4);

    // 新增运算符：只需要 new 一个 Pow 并放进容器
    ops.emplace_back(new Pow);

    cout << "\n=== after adding Pow (old classes and runAll untouched) ===" << endl;
    runAll(ops, 2, 10);

    return 0;
}

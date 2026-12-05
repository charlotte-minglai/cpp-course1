// 例8-7：变步长梯形积分法——类定义头文件
#ifndef TRAPZINT_H
#define TRAPZINT_H

// 抽象类 Function：把“被积函数”抽象成一个可调用对象
class Function
{
public:
    // 纯虚函数，重载函数调用运算符 ()
    virtual double operator()(double x) const = 0;
    virtual ~Function() {}
};

// 具体被积函数 f(x) = ln(1 + x) / (1 + x^2)
class MyFunction : public Function
{
public:
    double operator()(double x) const override;
};

// 抽象类 Integration：把“积分算法”抽象成一个可调用对象
class Integration
{
public:
    virtual double operator()(double a, double b, double eps) const = 0;
    virtual ~Integration() {}
};

// 变步长梯形积分法：通过 const Function& 持有被积函数，
// 运行时由实际对象决定调用哪个 operator()
class Trapz : public Integration
{
public:
    explicit Trapz(const Function &f) : f(f) {}
    double operator()(double a, double b, double eps) const override;

private:
    const Function &f;
};

#endif // TRAPZINT_H
